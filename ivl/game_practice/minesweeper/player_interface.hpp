#pragma once

#include "position"
#include "visible_state"
#include <span>

namespace ivl::games::minesweeper {
struct player_interface {
  virtual void new_game(const visible_state&) = 0;
  virtual position open_cell() = 0;
  virtual void uncovered_cells(std::span<const position>) = 0;
  virtual std::string name() = 0;
};
} // namespace ivl::games::minesweeper
