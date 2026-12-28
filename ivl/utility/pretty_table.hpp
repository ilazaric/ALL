#pragma once

#include <ivl/format>
#include <string>
#include <vector>

namespace ivl {
struct pretty_table {
  std::vector<std::vector<std::string>> rows;

  void append_row(auto&&... args) pre(rows.empty() || rows.front().size() == sizeof...(args)) {
    rows.push_back(std::vector<std::string>{fmt::format("{}", args)...});
  }

  void println(FILE* stream = stdout) const {
    if (rows.empty()) return (void)fmt::println(stream, "┌┐\n└┘");
    std::vector<size_t> widths(rows.front().size(), 0);
    for (auto&& row : rows)
      for (auto&& [width, value] : std::views::zip(widths, row)) width = std::max(width, value.size());
    {
      fmt::print(stream, "┌");
      for (auto&& width : widths) {
        if (&width != &widths[0]) fmt::print(stream, "┬");
        for (auto _ : std::views::indices(width + 2)) fmt::print(stream, "─");
      }
      fmt::println(stream, "┐");
    }
    for (auto&& row : rows) {
      if (&row != &rows[0]) {
        fmt::print(stream, "├");
        for (auto&& width : widths) {
          if (&width != &widths[0]) fmt::print(stream, "┼");
          for (auto _ : std::views::indices(width + 2)) fmt::print(stream, "─");
        }
        fmt::println(stream, "┤");
      }
      fmt::print(stream, "│");
      for (auto&& [width, value] : std::views::zip(widths, row)) fmt::print(stream, " {:^{}} │", value, width);
      fmt::println(stream);
    }
    {
      fmt::print(stream, "└");
      for (auto&& width : widths) {
        if (&width != &widths[0]) fmt::print(stream, "┴");
        for (auto _ : std::views::indices(width + 2)) fmt::print(stream, "─");
      }
      fmt::println(stream, "┘");
    }
  }
};
} // namespace ivl
