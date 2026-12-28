#pragma once

#include "player_interface"
#include <algorithm>
#include <ranges>
#include <ivl/format>

namespace ivl::games::minesweeper {
// Basically stupid, just searches in random order.
struct random_player : player_interface {
  size_t seed;
  std::mt19937 prng{seed};
  const visible_state* visible = nullptr;
  std::vector<position> positions;

  explicit random_player(size_t seed = 42) : seed(seed) {}

  void new_game(const visible_state& new_state) override {
    visible = &new_state;
    positions.clear();
    for (size_t x : std::views::indices(visible->width))
      for (size_t y : std::views::indices(visible->height)) positions.emplace_back(x, y);
  }

  position open_cell() override {
    std::ranges::shuffle(positions, prng);
    for (auto p : positions)
      if (visible->covered(p)) return p;
    contract_assert(false);
    std::unreachable();
  }

  void uncovered_cells(std::span<const position>) override {}

  std::string name() override { return fmt::format("random-player[seed={}]", seed); }
};
} // namespace ivl::games::minesweeper
