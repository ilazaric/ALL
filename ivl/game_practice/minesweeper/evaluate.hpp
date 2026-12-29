#pragma once

#include <ivl/utility/enum>
#include "hidden_state"
#include "player_interface"
#include "position"
#include "visible_state"
#include <utility>

namespace ivl::games::minesweeper {
enum class outcome_raw { WIN, LOSS };
using outcome = checked_enum<outcome_raw>;

outcome evaluate(const hidden_state& hidden, player_interface& player, std::vector<position>* moves = nullptr) {
  visible_state visible(hidden);
  player.new_game(std::as_const(visible));
  std::vector<position> uncovered;
  while (!visible.finished()) {
    position p = player.open_cell();
    contract_assert(visible.in_bounds(p));
    contract_assert(visible.covered(p));
    if (moves) moves->push_back(p);
    if (hidden[p]) return outcome::LOSS;
    uncovered.clear();
    uncovered.push_back(p);
    for (size_t i = 0; i < uncovered.size(); ++i) {
      p = uncovered[i];
      auto cnt = hidden.count_neighbour_bombs(p);
      visible[p] = (int8_t)cnt;
      if (cnt) continue;
      for (auto q : neighbours(p))
        if (visible.in_bounds(q) && visible.covered(q)) {
          uncovered.push_back(q);
          visible[q] = 0; // temporary
        }
    }
    visible.uncovered += uncovered.size();
    player.uncovered_cells(std::as_const(uncovered));
  }
  return outcome::WIN;
}

std::vector<size_t> evaluate_broadcast(std::span<const hidden_state> hiddens, std::span<player_interface*> players) {
  std::vector<size_t> ret(players.size(), 0);
  for (size_t i : std::views::indices(players.size()))
    for (auto&& hidden : hiddens) ret[i] += evaluate(hidden, *players[i]) == outcome::WIN;
  return ret;
}
} // namespace ivl::games::minesweeper
