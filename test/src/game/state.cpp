//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/connect_four.hpp>   // player, state
#include <tabula/game/state.hpp>    // state, state_player_t
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK
#include <concepts>                 // same_as
#include <set>                      // set

using namespace games;

BOOST_AUTO_TEST_SUITE(GameState)

BOOST_AUTO_TEST_CASE(ConnectFourStateIsAState)
{
        static_assert(tabula::state<connect_four::state>);
        static_assert(std::same_as<tabula::state_player_t<connect_four::state>, connect_four::player>);
        BOOST_CHECK(connect_four::state{}.to_move() == connect_four::player::first);
}

// A position is not a state: the discs on the board say nothing of whose turn it is.
BOOST_AUTO_TEST_CASE(APositionWithoutTheSideToMoveIsNotAState)
{
        static_assert(not tabula::state<decltype(connect_four::state::discs)>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(StatesKeyAnOrderedSet)
{
        auto moved        = connect_four::state{};
        moved.side        = connect_four::player::second;
        auto const states = std::set{connect_four::state{}, moved, connect_four::state{}};
        BOOST_CHECK(states.size() == 2);
}

BOOST_AUTO_TEST_SUITE_END()
