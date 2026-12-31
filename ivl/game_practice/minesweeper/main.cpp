#include <ivl/command_line_argument_parsing/implicit_exposed>
#include <ivl/utility/pretty_table>
#include "deducing_player"
#include "evaluate"
#include "guided_random_player"
#include "hidden_state"
#include "player_interface"
#include "position"
#include "random_player"
#include "stupid_player"
#include "visible_state"
#include <ranges>

// IVL execution_test('"$self" --board_count 100 --width 30 --height 16 --bomb_count 0')
// IVL execution_test('"$self" --board_count 100 --width 30 --height 16 --bomb_count 99')
// IVL execution_test('"$self" --first_move_free --board_count 100 --width 30 --height 16 --bomb_count 0')
// IVL execution_test('"$self" --first_move_free --board_count 100 --width 30 --height 16 --bomb_count 99')

namespace mine = ivl::games::minesweeper;

// IVL execution_test('"$self" --test1')
void test1() {
  mine::stupid_player deducing_next;
  mine::deducing_player deducing(deducing_next);
  mine::hidden_state state(2, 1, 1);
  state.println();
  contract_assert(evaluate(state, (mine::player_interface&)deducing) == mine::outcome::LOSS);
  std::swap(state.data[0], state.data[1]);
  state.println();
  contract_assert(evaluate(state, (mine::player_interface&)deducing) == mine::outcome::WIN);
}

// IVL execution_test('"$self" --test2')
void test2() {
  mine::stupid_player deducing_next;
  mine::deducing_player deducing(deducing_next);
  mine::hidden_state state(3, 2, 1);
  state.data[0] = false;
  for (auto i : std::views::indices(6)) {
    state.data[i] = true;
    state.println();
    ivl::fmt::println();
    auto _ = evaluate(state, deducing);
    state.data[i] = false;
  }
}

// IVL execution_test('"$self" --test3')
void test3() {
  mine::stupid_player deducing_next;
  mine::deducing_player deducing(deducing_next);
  mine::hidden_state state(4, 2, 1);
  state.data[0] = false;
  for (auto i : std::views::indices(state.data.size())) {
    state.data[i] = true;
    state.println();
    ivl::fmt::println();
    auto _ = evaluate(state, deducing);
    state.data[i] = false;
  }
}

void ivl_main(ivl::cmdline_parsing::implicit) {
  if (implicit_flag("test1")) return test1();
  if (implicit_flag("test2")) return test2();
  if (implicit_flag("test3")) return test3();
  mine::stupid_player stupid;
  mine::random_player random1;
  mine::random_player random2{1337};
  mine::random_player deducing_next(42);
  mine::deducing_player deducing(deducing_next);
  mine::guided_random_player deducing2_next(42);
  mine::deducing_player deducing2(deducing2_next);
  mine::guided_random_player deducing3_next(42);
  mine::deducing_player deducing3(deducing3_next, true);
  std::vector<mine::player_interface*> players{&stupid, &random1, &random2, &deducing, &deducing2, &deducing3};
  std::mt19937 prng(implicit_value("seed", 42ull));
  auto hiddens = implicit_flag("first_move_free")
                 ? mine::safe_first_population(
                     implicit_value<size_t>("board_count"), implicit_value<size_t>("width"),
                     implicit_value<size_t>("height"), implicit_value<size_t>("bomb_count"), prng
                   )
                 : mine::population(
                     implicit_value<size_t>("board_count"), implicit_value<size_t>("width"),
                     implicit_value<size_t>("height"), implicit_value<size_t>("bomb_count"), prng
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
}
