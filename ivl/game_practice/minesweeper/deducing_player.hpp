#pragma once

#include <ivl/format>
#include <ivl/utility/enum>
#include "player_interface"
#include <algorithm>
#include <memory>
#include <ranges>

namespace ivl::games::minesweeper {
// Simple deduction on which are bombs, if no obvious move can be made it delegates.
struct deducing_player : player_interface {
  player_interface* next_player;

  explicit deducing_player(player_interface& next) : next_player(&next) {}

  const visible_state* visible = nullptr;

  enum class info_raw { UNKNOWN, BOMB, CLEAR };
  using info = checked_enum<info_raw>;
  std::vector<info> infos_storage;
  std::mdspan<info, std::dims<2>> infos;

  void new_game(const visible_state& new_state) override {
    next_player->new_game(new_state);
    visible = &new_state;
    infos_storage.clear();
    infos_storage.resize(visible->width * visible->height, info::UNKNOWN);
    infos = std::mdspan(infos_storage.data(), visible->width, visible->height);
  }

  bool nothing_deducible() {
    for (auto x : std::views::indices(visible->width))
      for (auto y : std::views::indices(visible->height)) check_deduction(x, y);
    for (auto x : std::views::indices(visible->width))
      for (auto y : std::views::indices(visible->height))
        if (visible->covered(x, y) && infos[x, y] == info::CLEAR) return false;
    return true;
  }

  position open_cell() override {
    for (auto x : std::views::indices(visible->width))
      for (auto y : std::views::indices(visible->height))
        if (visible->covered(x, y) && infos[x, y] == info::CLEAR) return {x, y};
    contract_assert(((deducing_player*)this)->nothing_deducible());
    return next_player->open_cell();
  }

  void set_info(position p, info i) {
    contract_assert(visible->in_bounds(p));
    contract_assert(i != info::UNKNOWN);
    if (infos[p.x, p.y] != i) {
      contract_assert(infos[p.x, p.y] == info::UNKNOWN);
      infos[p.x, p.y] = i;
    }
    for (auto q : neighbours(p)) check_deduction(q);
  }

  void check_deduction(position p) { return check_deduction(p.x, p.y); }
  void check_deduction(size_t x, size_t y) {
    if (x >= visible->width) return;
    if (y >= visible->height) return;
    if (visible->covered(x, y)) return;
    // Uncovered and not set, will be checked soon.
    if (infos[x, y] == info::UNKNOWN) return;
    auto count = (*visible)[x, y];
    contract_assert(count >= 0 && count <= 8);
    // TODO: container, enum -> T
    int8_t unknowns = 0;
    int8_t clears = 0;
    int8_t bombs = 0;
    for (auto p : neighbours(x, y))
      // TODO: checked_enum should be switchable
      if (visible->in_bounds(p)) switch (infos[p.x, p.y].get()) {
        case info::UNKNOWN.get():
          ++unknowns;
          break;
        case info::BOMB.get():
          ++bombs;
          break;
        case info::CLEAR.get():
          ++clears;
          break;
        }
    if (unknowns == 0) return;
    if (count - bombs != 0 && count - bombs != unknowns) return;
    info deduced = count == bombs ? info::CLEAR : info::BOMB;
    for (auto p : neighbours(x, y))
      if (visible->in_bounds(p) && infos[p.x, p.y] == info::UNKNOWN) set_info(p, deduced);
  }

  void uncovered_cells(std::span<const position> cells) override {
    next_player->uncovered_cells(cells);
    for (auto p : cells) set_info(p, info::CLEAR);
  }

  std::string name() override { return fmt::format("deducing-player[next={}]", next_player->name()); }
};
} // namespace ivl::games::minesweeper
