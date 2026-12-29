#pragma once

#include "info"
#include "position"
#include "visible_state"
#include <span>

namespace ivl::games::minesweeper {
struct player_interface {
  virtual void new_game(const visible_state&) = 0;
  virtual void new_game(const visible_state& v, std::mdspan<info, std::dims<2>>) { return new_game(v); }
  virtual position open_cell() = 0;
  virtual void uncovered_cells(std::span<const position>) = 0;
  virtual std::string name() = 0;
};
} // namespace ivl::games::minesweeper
