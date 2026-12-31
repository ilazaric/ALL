#pragma once

#include <array>
#include <cstddef>

namespace ivl::games::minesweeper {
struct position {
  size_t x, y;
};

std::array<position, 9> neighbours(size_t x, size_t y) {
  std::array<position, 9> ret;
  position* ptr = &ret[0];
  for (size_t i = -1; i != 2; ++i)
    for (size_t j = -1; j != 2; ++j) *ptr++ = {x + i, y + j};
  return ret;
}

std::array<position, 25> neighbours2(size_t x, size_t y) {
  std::array<position, 25> ret;
  position* ptr = &ret[0];
  for (size_t i = -2; i != 3; ++i)
    for (size_t j = -2; j != 3; ++j) *ptr++ = {x + i, y + j};
  return ret;
}

std::array<position, 9> neighbours(position p) { return neighbours(p.x, p.y); }

std::array<position, 25> neighbours2(position p) { return neighbours2(p.x, p.y); }

// Also known as L1.
size_t manhattan_distance(position p, position q) {
  auto f = [](size_t a, size_t b) { return a < b ? b - a : a - b; };
  return f(p.x, q.x) + f(p.y, q.y);
}

// Also known as Linf.
size_t max_distance(position p, position q) {
  auto f = [](size_t a, size_t b) { return a < b ? b - a : a - b; };
  return std::max(f(p.x, q.x), f(p.y, q.y));
}
} // namespace ivl::games::minesweeper
