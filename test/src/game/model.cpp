//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/connect_four.hpp>   // model, player, state
#include <tabula/game/model.hpp>    // count, detect, game, model_action_t, transition_model
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <concepts>                 // same_as
#include <initializer_list>         // initializer_list

using namespace tabula;
using namespace games;

BOOST_AUTO_TEST_SUITE(GameModel)

namespace {

constexpr auto play(std::initializer_list<int> files) -> connect_four::state
{
        auto s = connect_four::state{};
        for (auto const file : files) {
                s = connect_four::model{}.result(s, file);
        }
        return s;
}

} // namespace

BOOST_AUTO_TEST_CASE(ConnectFourIsAGame)
{
        static_assert(transition_model<connect_four::model, connect_four::state>);
        static_assert(game<connect_four::model, connect_four::state>);
        static_assert(std::same_as<model_action_t<connect_four::model, connect_four::state>, int>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(CountAndDetectFollowTheActions)
{
        constexpr auto m = connect_four::model{};
        static_assert(count(m, connect_four::state{}) == 7 and detect(m, connect_four::state{}));
        static_assert(count(m, play({0, 0, 0, 0, 0, 0})) == 6);
        BOOST_CHECK(true);
}

// A line of four on any of the four axes ends play: a file, a rank and both diagonals.
BOOST_AUTO_TEST_CASE(ALineOfFourEndsPlay)
{
        constexpr auto m = connect_four::model{};
        for (auto const& s : {play({0, 1, 0, 1, 0, 1, 0}), play({0, 0, 1, 1, 2, 2, 3}), play({0, 1, 1, 2, 2, 3, 2, 3, 3, 0, 3}), play({6, 5, 5, 4, 4, 3, 4, 3, 3, 6, 3})}) {
                BOOST_CHECK(s.line_of_four);
                BOOST_CHECK(m.is_terminal(s));
                BOOST_CHECK(not detect(m, s));
                BOOST_CHECK_EQUAL(count(m, s), 0);
                BOOST_CHECK_EQUAL(m.utility(s, connect_four::player::first), +1);
                BOOST_CHECK_EQUAL(m.utility(s, connect_four::player::second), -1);
        }
}

BOOST_AUTO_TEST_CASE(ThreeInALineDoesNotEndPlay)
{
        constexpr auto m = connect_four::model{};
        auto const s     = play({0, 1, 0, 1, 0});
        BOOST_CHECK(not s.line_of_four);
        BOOST_CHECK(not m.is_terminal(s));
        BOOST_CHECK_EQUAL(m.utility(s, m.to_move(s)), 0);
}

BOOST_AUTO_TEST_SUITE_END()
