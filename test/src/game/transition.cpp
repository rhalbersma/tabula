//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/connect_four.hpp>     // embedded_7x7, game, player, state, transition
#include <tabula/game/transition.hpp> // transition, transition_action_t, transition_state_t
#include <tabula/square.hpp>          // square
#include <boost/test/unit_test.hpp>   // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <concepts>                   // same_as
#include <initializer_list>           // initializer_list
#include <ranges>                     // empty, size

using namespace games;

BOOST_AUTO_TEST_SUITE(GameTransition)

namespace {

constexpr auto play(std::initializer_list<int> files) -> connect_four::state
{
        auto s = connect_four::state{};
        for (auto const file : files) {
                s = connect_four::transition{}.apply(s, file);
        }
        return s;
}

} // namespace

BOOST_AUTO_TEST_CASE(ConnectFourTransitionIsATransition)
{
        static_assert(tabula::transition<connect_four::transition>);
        static_assert(std::same_as<tabula::transition_state_t<connect_four::transition>, connect_four::state>);
        static_assert(std::same_as<tabula::transition_action_t<connect_four::transition const&>, int>);
        BOOST_CHECK(true);
}

// A game holds its transition rather than being one, so the game is not passed where the transition is asked for.
BOOST_AUTO_TEST_CASE(AGameIsNotItsTransition)
{
        static_assert(not tabula::transition<connect_four::game>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(SizeAndEmptyAgreeWithTheGeneratedActions)
{
        constexpr auto t = connect_four::transition{};
        for (auto const& s : {connect_four::state{}, play({0, 0, 0, 0, 0, 0}), play({0, 1, 0, 1, 0, 1, 0})}) {
                BOOST_CHECK_EQUAL(t.size(s), std::ranges::size(t.generate(s)));
                BOOST_CHECK_EQUAL(t.empty(s), std::ranges::empty(t.generate(s)));
        }
        static_assert(t.size(connect_four::state{}) == 7 and not t.empty(connect_four::state{}));
        static_assert(t.size(play({0, 0, 0, 0, 0, 0})) == 6);
}

BOOST_AUTO_TEST_CASE(ApplyingDropsADiscAndPassesTheTurn)
{
        auto const s     = play({3});
        auto const place = connect_four::embedded_7x7[tabula::square{.file = 3, .rank = 0}];
        BOOST_CHECK(s.discs[place] == connect_four::player::first);
        BOOST_CHECK(s.to_move() == connect_four::player::second);
        BOOST_CHECK_EQUAL(s.heights[3], 1);
}

BOOST_AUTO_TEST_SUITE_END()
