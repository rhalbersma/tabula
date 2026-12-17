//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/connect_four.hpp>   // game, player, state, transition
#include <tabula/game/game.hpp>     // game, game_action_t, game_player_t, game_state_t, game_transition_t
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <concepts>                 // same_as
#include <initializer_list>         // initializer_list

using namespace games;

BOOST_AUTO_TEST_SUITE(GameGame)

namespace {

constexpr auto play(std::initializer_list<int> files) -> connect_four::state
{
        auto s = connect_four::game{}.initial();
        for (auto const file : files) {
                s = connect_four::game{}.transition().apply(s, file);
        }
        return s;
}

} // namespace

BOOST_AUTO_TEST_CASE(ConnectFourIsAGame)
{
        static_assert(tabula::game<connect_four::game>);
        static_assert(std::same_as<tabula::game_transition_t<connect_four::game>, connect_four::transition>);
        static_assert(std::same_as<tabula::game_state_t<connect_four::game>, connect_four::state>);
        static_assert(std::same_as<tabula::game_action_t<connect_four::game>, int>);
        static_assert(std::same_as<tabula::game_player_t<connect_four::game>, connect_four::player>);
        BOOST_CHECK(true);
}

// A transition says how play moves on, not where it starts or ends, so it is not passed where a game is asked for.
BOOST_AUTO_TEST_CASE(ATransitionIsNotAGame)
{
        static_assert(not tabula::game<connect_four::transition>);
        BOOST_CHECK(true);
}

// A line of four on any of the four axes ends play: a file, a rank and both diagonals.
BOOST_AUTO_TEST_CASE(ALineOfFourEndsPlay)
{
        constexpr auto g = connect_four::game{};
        for (auto const& s : {play({0, 1, 0, 1, 0, 1, 0}), play({0, 0, 1, 1, 2, 2, 3}), play({0, 1, 1, 2, 2, 3, 2, 3, 3, 0, 3}), play({6, 5, 5, 4, 4, 3, 4, 3, 3, 6, 3})}) {
                BOOST_CHECK(s.line_of_four);
                BOOST_CHECK(g.is_terminal(s));
                BOOST_CHECK(g.transition().empty(s));
                BOOST_CHECK_EQUAL(g.utility(s, connect_four::player::first), +1);
                BOOST_CHECK_EQUAL(g.utility(s, connect_four::player::second), -1);
        }
}

BOOST_AUTO_TEST_CASE(ThreeInALineDoesNotEndPlay)
{
        constexpr auto g = connect_four::game{};
        auto const s     = play({0, 1, 0, 1, 0});
        BOOST_CHECK(not s.line_of_four);
        BOOST_CHECK(not g.is_terminal(s));
        BOOST_CHECK_EQUAL(g.utility(s, s.to_move()), 0);
}

BOOST_AUTO_TEST_SUITE_END()
