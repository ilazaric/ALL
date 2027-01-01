#pragma once

#include "hidden_state"
#include "position"
#include <cstddef>
#include <vector>

namespace ivl::games::minesweeper {
struct visible_state {
  size_t width;
  size_t height;
  size_t bomb_count;
  size_t uncovered = 0;
  std::vector<int8_t> data;

  visible_state(size_t width, size_t height, size_t bomb_count) pre(bomb_count <= width * height)
      : width(width), height(height), bomb_count(bomb_count), data(width * height, (int8_t)-1) {}

  explicit visible_state(const hidden_state& hidden) : visible_state(hidden.width, hidden.height, hidden.bomb_count) {}

  auto to_mdspan(this auto&& self) { return std::mdspan(self.data.data(), self.width, self.height); }

  decltype(auto) operator[](this auto&& self, size_t x, size_t y) pre(x < self.width) pre(y < self.height) {
    return self.to_mdspan()[x, y];
  }

  decltype(auto) operator[](this auto&& self, position p) { return self[p.x, p.y]; }

  bool finished() const { return uncovered + bomb_count == width * height; }

  bool in_bounds(size_t x, size_t y) const { return x < width && y < height; }
  bool in_bounds(position p) const { return in_bounds(p.x, p.y); }

  bool covered(size_t x, size_t y) const pre(in_bounds(x, y)) { return (*this)[x, y] == -1; }
  bool covered(position p) const pre(in_bounds(p)) { return (*this)[p] == -1; }

  auto width_range() const { return std::views::indices(width); }
  auto height_range() const { return std::views::indices(height); }
  auto position_range() const {
    return std::views::cartesian_product(width_range(), height_range()) |
           std::views::transform([](auto&& xy) { return position{std::get<0>(xy), std::get<1>(xy)}; });
  }

  auto neighbour_n_range(size_t x, size_t y, size_t n) const {
    return std::views::cartesian_product(
             std::views::iota(x < n ? 0 : x - n, x + n + 1 > width ? width : x + n + 1),
             std::views::iota(y < n ? 0 : y - n, y + n + 1 > height ? height : y + n + 1)
           ) |
           std::views::transform([](auto&& xy) { return position{std::get<0>(xy), std::get<1>(xy)}; });
  }
  auto neighbour_n_range(position p, size_t n) const { return neighbour_n_range(p.x, p.y, n); }

  auto neighbour_range(position p) const { return neighbour_n_range(p, 1); }
  auto neighbour_range(size_t x, size_t y) const { return neighbour_n_range(x, y, 1); }
  auto neighbour_2_range(position p) const { return neighbour_n_range(p, 2); }
  auto neighbour_2_range(size_t x, size_t y) const { return neighbour_n_range(x, y, 2); }
};
} // namespace ivl::games::minesweeper
