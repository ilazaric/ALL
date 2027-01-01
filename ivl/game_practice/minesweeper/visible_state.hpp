#pragma once

#include <ivl/utility/shaped_vector>
#include "common_state"
#include "position"
#include <cstddef>

namespace ivl::games::minesweeper {
struct visible_state : common_state, shaped_vector<int8_t, 2> {
  size_t uncovered = 0;

  visible_state(size_t width, size_t height, size_t bomb_count) pre(bomb_count <= width * height)
      : common_state(width, height, bomb_count), shaped_vector(-1, width, height) {}

  explicit visible_state(const common_state& common) : visible_state(common.width, common.height, common.bomb_count) {}

  bool finished() const { return uncovered + bomb_count == width * height; }

  bool covered(size_t x, size_t y) const pre(in_bounds(x, y)) { return (*this)[x, y] == -1; }
  bool covered(position p) const pre(in_bounds(p)) { return (*this)[p] == -1; }
};
} // namespace ivl::games::minesweeper
