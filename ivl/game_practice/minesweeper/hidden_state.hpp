#pragma once

#include <ivl/format>
#include <ivl/utility/shaped_vector>
#include "common_state"
#include "position"
#include <cstddef>
#include <mdspan>
#include <optional>
#include <random>
#include <ranges>
#include <vector>

namespace ivl::games::minesweeper {
struct hidden_state : common_state, shaped_vector<bool, 2> {
  std::optional<position> first_move;

  hidden_state(size_t width, size_t height, size_t bomb_count, position first, auto&& prng) pre(width) pre(height) pre(
    bomb_count <= width * height
  ) pre(first.x < width && first.y < height)
      : common_state(width, height, bomb_count), shaped_vector(false, width, height), first_move(first) {
    auto leftover = bomb_count;
    auto total = width * height;
    for (auto p : neighbour_range(first)) --total, (*this)[p] = true;
    contract_assert(leftover <= total);
    size_t offset = 0;
    for (auto i : std::views::indices(total)) {
      while (data[i + offset]) data[i + offset++] = false;
      data[i + offset] = std::uniform_int_distribution<size_t>(0, total - i - 1)(prng) < leftover;
      if (data[i + offset]) --leftover;
    }
    while (total + offset < width * height && data[total + offset]) data[total + offset++] = false;
    contract_assert(leftover == 0);
    contract_assert(total + offset == width * height);
  }

  hidden_state(size_t width, size_t height, size_t bomb_count, auto&& prng) pre(bomb_count <= width * height)
      : common_state(width, height, bomb_count), shaped_vector(false, width, height) {
    auto leftover = bomb_count;
    for (auto i : std::views::indices(width * height)) {
      data[i] = std::uniform_int_distribution<size_t>(0, width * height - i - 1)(prng) < leftover;
      if (data[i]) --leftover;
    }
    contract_assert(leftover == 0);
  }

  // If you want to do your own bomb placement.
  hidden_state(size_t width, size_t height, size_t bomb_count) pre(bomb_count <= width * height)
      : common_state(width, height, bomb_count), shaped_vector(false, width, height) {
    for (auto i : std::views::indices(bomb_count)) data[i] = true;
  }

  size_t count_neighbour_bombs(size_t x, size_t y) const pre(in_bounds(x, y)) {
    size_t ret = 0;
    for (auto q : neighbour_range(x, y)) ret += (*this)[q];
    return ret;
  }
  size_t count_neighbour_bombs(position p) const { return count_neighbour_bombs(p.x, p.y); }

  void println(FILE* stream = stdout) const {
    for (auto y : height_range()) {
      for (auto x : width_range()) fmt::print(stream, "{}", (*this)[x, y] ? 'X' : '.');
      fmt::println(stream);
    }
  }
};

std::vector<hidden_state> population(size_t n, size_t width, size_t height, size_t bomb_count, auto&& prng) {
  return std::vector<hidden_state>(std::from_range, std::views::indices(n) | std::views::transform([&](auto) {
                                                      return hidden_state(width, height, bomb_count, prng);
                                                    }));
}

std::vector<hidden_state> safe_first_population(size_t n, size_t width, size_t height, size_t bomb_count, auto&& prng) {
  return std::vector<hidden_state>(std::from_range, std::views::indices(n) | std::views::transform([&](auto) {
                                                      return hidden_state(
                                                        width, height, bomb_count,
                                                        {std::uniform_int_distribution<size_t>(0, width - 1)(prng),
                                                         std::uniform_int_distribution<size_t>(0, height - 1)(prng)},
                                                        prng
                                                      );
                                                    }));
}
} // namespace ivl::games::minesweeper
