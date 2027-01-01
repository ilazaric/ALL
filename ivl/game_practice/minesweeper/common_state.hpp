#pragma once

#include "position"
#include <cstddef>
#include <ranges>

namespace ivl::games::minesweeper {
struct common_state {
  size_t width;
  size_t height;
  size_t bomb_count;

  bool in_bounds(size_t x, size_t y) const { return x < width && y < height; }
  bool in_bounds(position p) const { return in_bounds(p.x, p.y); }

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
