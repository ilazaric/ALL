#pragma once

#include <ivl/format>
#include <ivl/utility/enum_array>
#include <ivl/utility/shaped_vector>
#include "info"
#include "player_interface"
#include <algorithm>
#include <memory>
#include <ranges>

namespace ivl::games::minesweeper {
// Simple deduction on which are bombs, if no obvious move can be made it delegates.
struct deducing_player : player_interface {
  player_interface* next_player;
  bool do_set_delta;

  explicit deducing_player(player_interface& next, bool do_set_delta = false)
      : next_player(&next), do_set_delta(do_set_delta) {}

  const visible_state* visible = nullptr;

  shaped_vector<info, 2> infos;
  shaped_vector<enum_array<info, int8_t>, 2> locals;

  bool didnt_explode = false;
  bool shouldnt_explode = false;

  void check_explosion() {
    contract_assert(!shouldnt_explode || didnt_explode);
    shouldnt_explode = false;
    didnt_explode = false;
  }

  void new_game(const visible_state& new_state) override {
    check_explosion();
    visible = &new_state;
    infos.clear();
    infos.reshape(info::UNKNOWN, visible->width, visible->height);
    locals.clear();
    locals.reshape(enum_array<info, int8_t>{}, visible->width, visible->height);
    for (auto [x, y] : visible->position_range())
      locals[x, y][info::UNKNOWN] =
        (3 - (x == 0) - (x == visible->width - 1)) * (3 - (y == 0) - (y == visible->height - 1));
    next_player->new_game(new_state, infos);
  }

  bool nothing_deducible() {
    for (auto p : visible->position_range()) check_deduction(p);
    if (do_set_delta)
      for (auto p : visible->position_range())
        for (auto q : visible->neighbour_2_range(p)) check_set_deduction(p, q);
    for (auto [x, y] : visible->position_range())
      if (visible->covered(x, y) && infos[x, y] == info::CLEAR) return false;
    return true;
  }

  position open_cell() override {
    check_explosion();
    for (auto [x, y] : visible->position_range())
      if (visible->covered(x, y) && infos[x, y] == info::CLEAR) {
        shouldnt_explode = true;
        return {x, y};
      }
    contract_assert(((deducing_player*)this)->nothing_deducible());
    return next_player->open_cell();
  }

  void set_info(position p, info i) {
    contract_assert(visible->in_bounds(p));
    contract_assert(i != info::UNKNOWN);
    if (infos[p.x, p.y] != i) {
      contract_assert(infos[p.x, p.y] == info::UNKNOWN);
      infos[p.x, p.y] = i;
      for (auto q : visible->neighbour_range(p))
        if (visible->in_bounds(q)) ++locals[q.x, q.y][i], --locals[q.x, q.y][info::UNKNOWN];
    }
    // Even if no new info, we might've uncovered new cells since.
    for (auto q : visible->neighbour_range(p)) check_deduction(q);
    if (do_set_delta)
      for (auto q : visible->neighbour_range(p))
        for (auto r : visible->neighbour_2_range(q)) check_set_deduction(q, r);
  }

  void check_set_deduction(position p, position q) {
    if (!visible->in_bounds(p) || visible->covered(p)) return;
    if (!visible->in_bounds(q) || visible->covered(q)) return;
    if (infos[p.x, p.y] == info::UNKNOWN) return;
    if (infos[q.x, q.y] == info::UNKNOWN) return;
    auto pn = locals[p.x, p.y];
    auto qn = locals[q.x, q.y];
    size_t overlap = 0;
    for (auto c : visible->neighbour_range(p))
      if (visible->in_bounds(c) && infos[c.x, c.y] == info::UNKNOWN && max_distance(c, q) <= 1) ++overlap;
    size_t pb = (*visible)[p] - pn[info::BOMB];
    size_t qb = (*visible)[q] - qn[info::BOMB];
    auto lambda = [&](position p, position q, info i) {
      for (auto c : visible->neighbour_range(p))
        if (visible->in_bounds(c) && infos[c.x, c.y] == info::UNKNOWN && max_distance(c, q) > 1) set_info(c, i);
    };
    if (pb >= pn[info::UNKNOWN] - overlap && qb <= overlap && pb - (pn[info::UNKNOWN] - overlap) == qb) {
      lambda(p, q, info::BOMB);
      lambda(q, p, info::CLEAR);
    }
    if (qb >= qn[info::UNKNOWN] - overlap && pb <= overlap && qb - (qn[info::UNKNOWN] - overlap) == pb) {
      lambda(p, q, info::CLEAR);
      lambda(q, p, info::BOMB);
    }
  }

  void check_deduction(position p) { return check_deduction(p.x, p.y); }
  void check_deduction(size_t x, size_t y) {
    if (x >= visible->width) return;
    if (y >= visible->height) return;
    if (visible->covered(x, y)) return;
    // Uncovered and not set, will be set and checked soon.
    if (infos[x, y] == info::UNKNOWN) return;
    auto count = (*visible)[x, y];
    contract_assert(count >= 0 && count <= 8);
    auto counts = locals[x, y];
    if (counts[info::UNKNOWN] == 0) return;
    if (count - counts[info::BOMB] != 0 && count - counts[info::BOMB] != counts[info::UNKNOWN]) return;
    info deduced = count == counts[info::BOMB] ? info::CLEAR : info::BOMB;
    for (auto p : visible->neighbour_range(x, y))
      if (visible->in_bounds(p) && infos[p.x, p.y] == info::UNKNOWN) set_info(p, deduced);
  }

  void uncovered_cells(std::span<const position> cells) override {
    if (!cells.empty()) didnt_explode = true;
    next_player->uncovered_cells(cells);
    for (auto p : cells) set_info(p, info::CLEAR);
  }

  std::string name() override {
    return fmt::format("deducing-player[do_set_delta={}] -> {}", do_set_delta, next_player->name());
  }
};
} // namespace ivl::games::minesweeper
