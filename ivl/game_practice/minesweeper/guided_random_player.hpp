#pragma once

#include <ivl/format>
#include "info"
#include "player_interface"
#include <algorithm>
#include <memory>
#include <ranges>

namespace ivl::games::minesweeper {
// Guesses based on probabilities generated from deduced information.
struct guided_random_player : player_interface {
  size_t seed;
  std::mt19937 prng{seed};

  explicit guided_random_player(size_t seed = 42) : seed(seed) {}

  const visible_state* visible = nullptr;
  std::mdspan<const info, std::dims<2>> infos;

  std::vector<float> weights_storage;
  std::mdspan<float, std::dims<2>> weights;

  void new_game(const visible_state&) override { contract_assert(false); }
  void new_game(const visible_state& new_state, std::mdspan<info, std::dims<2>> new_infos) override {
    visible = &new_state;
    infos = new_infos;
    weights_storage.clear();
    weights_storage.resize(visible->width * visible->height, 0.0f);
    weights = std::mdspan(weights_storage.data(), visible->width, visible->height);
  }

  position open_cell() override {
    size_t leftover = visible->bomb_count;
    for (auto [x, y] : visible->position_range())
      if (infos[x, y] == info::BOMB) --leftover, weights[x, y] = 0.0f;
      else if (!visible->covered(x, y)) weights[x, y] = 0.0f;
      else if (infos[x, y] == info::CLEAR) weights[x, y] = 1.0f;
    float base = (float)(visible->width * visible->height - visible->uncovered - leftover) /
                 (float)(visible->width * visible->height - visible->uncovered);
    for (auto [x, y] : visible->position_range())
      if (infos[x, y] == info::UNKNOWN) weights[x, y] = base;

    for (auto [x, y] : visible->position_range())
      if (!visible->covered(x, y)) {
        // TODO: container, enum -> T
        int8_t unknowns = 0;
        int8_t clears = 0;
        int8_t bombs = 0;
        for (auto p : neighbours(x, y))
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
        if (unknowns == 0) continue;
        float current = (float)(unknowns - (*visible)[x, y] + bombs) / (float)unknowns;
        for (auto p : neighbours(x, y))
          if (visible->in_bounds(p) && infos[p.x, p.y] == info::UNKNOWN)
            weights[p.x, p.y] = std::min(weights[p.x, p.y], current);
      }

    base = std::ranges::max(weights_storage);
    contract_assert(base > 1e-5);
    position ret;
    size_t count = 0;
    for (auto [x, y] : visible->position_range())
      if (weights[x, y] > base - 1e-5 && std::uniform_int_distribution<size_t>(0, count++)(prng) == 0) ret = {x, y};

    contract_assert(count > 0);
    return ret;
  }

  void uncovered_cells(std::span<const position>) override {}

  std::string name() override { return fmt::format("guided-random-player[seed={}]", seed); }
};
} // namespace ivl::games::minesweeper
