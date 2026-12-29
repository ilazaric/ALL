#pragma once

#include <ivl/format>
#include "position"
#include <cstddef>
#include <mdspan>
#include <random>
#include <ranges>
#include <vector>

namespace ivl::games::minesweeper {
struct hidden_state {
  size_t width;
  size_t height;
  size_t bomb_count;
  std::vector<bool> data;

  hidden_state(size_t width, size_t height, size_t bomb_count, auto&& prng) pre(bomb_count <= width * height)
      : width(width), height(height), bomb_count(bomb_count), data(width * height, false) {
    auto leftover = bomb_count;
    for (auto i : std::views::indices(width * height)) {
      data[i] = std::uniform_int_distribution<size_t>(0, width * height - i - 1)(prng) < leftover;
      if (data[i]) --leftover;
    }
    contract_assert(leftover == 0);
  }

  // If you want to do your own bomb placement.
  hidden_state(size_t width, size_t height, size_t bomb_count) pre(bomb_count <= width * height)
      : width(width), height(height), bomb_count(bomb_count), data(width * height, false) {
    for (auto i : std::views::indices(bomb_count)) data[i] = true;
  }

  auto to_mdspan(this auto&& self) { return std::mdspan(self.data.data(), self.width, self.height); }

  decltype(auto) operator[](this auto&& self, size_t x, size_t y) pre(x < self.width) pre(y < self.height) {
    return self.to_mdspan()[x, y];
  }

  decltype(auto) operator[](this auto&& self, position p) { return self[p.x, p.y]; }

  size_t count_neighbour_bombs(size_t x, size_t y) const pre(x < width) pre(y < height) {
    size_t ret = 0;
    for (auto q : neighbours(x, y))
      if (q.x < width && q.y < height) ret += (*this)[q];
    return ret;
  }

  bool in_bounds(size_t x, size_t y) const { return x < width && y < height; }
  bool in_bounds(position p) const { return in_bounds(p.x, p.y); }

  size_t count_neighbour_bombs(position p) const { return count_neighbour_bombs(p.x, p.y); }

  void println(FILE* stream = stdout) const {
    for (auto y : std::views::indices(height)) {
      for (auto x : std::views::indices(width)) fmt::print(stream, "{}", (*this)[x, y] ? 'X' : '.');
      fmt::println(stream);
    }
  }
};

std::vector<hidden_state> population(size_t n, size_t width, size_t height, size_t bomb_count, auto&& prng) {
  return std::vector<hidden_state>(std::from_range, std::views::indices(n) | std::views::transform([&](auto) {
                                                      return hidden_state(width, height, bomb_count, prng);
                                                    }));
}
} // namespace ivl::games::minesweeper
