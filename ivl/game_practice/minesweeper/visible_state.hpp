#pragma once

#include "common_state"
#include "hidden_state"
#include "position"
#include <cstddef>
#include <vector>

namespace ivl::games::minesweeper {
struct visible_state : common_state {
  size_t uncovered = 0;
  std::vector<int8_t> data;

  visible_state(size_t width, size_t height, size_t bomb_count) pre(bomb_count <= width * height)
      : common_state(width, height, bomb_count), data(width * height, (int8_t)-1) {}

  explicit visible_state(const hidden_state& hidden) : visible_state(hidden.width, hidden.height, hidden.bomb_count) {}

  auto to_mdspan(this auto&& self) { return std::mdspan(self.data.data(), self.width, self.height); }

  decltype(auto) operator[](this auto&& self, size_t x, size_t y) pre(x < self.width) pre(y < self.height) {
    return self.to_mdspan()[x, y];
  }

  decltype(auto) operator[](this auto&& self, position p) { return self[p.x, p.y]; }

  bool finished() const { return uncovered + bomb_count == width * height; }

  bool covered(size_t x, size_t y) const pre(in_bounds(x, y)) { return (*this)[x, y] == -1; }
  bool covered(position p) const pre(in_bounds(p)) { return (*this)[p] == -1; }
};
} // namespace ivl::games::minesweeper
