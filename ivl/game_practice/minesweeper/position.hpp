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

std::array<position, 9> neighbours(position p) { return neighbours(p.x, p.y); }
} // namespace ivl::games::minesweeper
