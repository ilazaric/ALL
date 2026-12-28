#pragma once

#include "player_interface"
#include <ranges>

namespace ivl::games::minesweeper {
// Just plays the first uncovered spot it finds, no brain.
struct stupid_player : player_interface {
  const visible_state* visible = nullptr;

  void new_game(const visible_state& new_state) override { visible = &new_state; }

  position open_cell() override {
    for (size_t x : std::views::indices(visible->width))
      for (size_t y : std::views::indices(visible->height))
        if (visible->covered(x, y)) return {x, y};
    contract_assert(false);
    std::unreachable();
  }

  void uncovered_cells(std::span<const position>) override {}

  std::string name() override { return "stupid-player"; }
};
} // namespace ivl::games::minesweeper
