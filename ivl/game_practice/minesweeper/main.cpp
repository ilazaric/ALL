#include <ivl/command_line_argument_parsing/implicit_exposed>
#include <ivl/utility/pretty_table>
#include "evaluate"
#include "hidden_state"
#include "player_interface"
#include "position"
#include "random_player"
#include "stupid_player"
#include "visible_state"
#include <ranges>

// IVL execution_test('"$self" --board_count 100 --width 30 --height 16 --bomb_count 0')
// IVL execution_test('"$self" --board_count 100 --width 30 --height 16 --bomb_count 99')

int ivl_main(ivl::cmdline_parsing::implicit) {
  namespace mine = ivl::games::minesweeper;
  mine::stupid_player stupid;
  mine::random_player random1;
  mine::random_player random2{1337};
  std::vector<mine::player_interface*> players{&stupid, &random1, &random2};
  std::mt19937 prng(implicit_value("seed", 42ull));
  auto hiddens = mine::population(
    implicit_value<size_t>("board_count"), implicit_value<size_t>("width"), implicit_value<size_t>("height"),
    implicit_value<size_t>("bomb_count"), prng
  );
  auto outcomes = mine::evaluate_broadcast(hiddens, players);
  ivl::pretty_table table;
  table.append_row("name", "win count", "loss count", "win percentage");
  for (auto&& [player, outcome] : std::views::zip(players, outcomes)) {
    table.append_row(
      player->name(), outcome, hiddens.size() - outcome,
      ivl::fmt::format("{:>6.2f}%", (double)outcome / (double)hiddens.size() * 100)
    );
  }
  table.println();
  return 0;
}
