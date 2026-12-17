//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <tabula/game/action.hpp>   // action
#include <tabula/square.hpp>        // square
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK
#include <utility>                  // pair

BOOST_AUTO_TEST_SUITE(GameAction)

// A file to drop on, and a from-to pair of indices, as Connect Four and a draughts engine list their moves.
BOOST_AUTO_TEST_CASE(FilesAndIndexPairsAreActions)
{
        static_assert(tabula::action<int>);
        static_assert(tabula::action<std::pair<int, int>>);
        BOOST_CHECK(true);
}

// A square compares equal but is not ordered, so the squares placed on in Othello or Go cannot key an ordered set.
BOOST_AUTO_TEST_CASE(AnUnorderedSquareIsNotAnAction)
{
        static_assert(not tabula::action<tabula::square>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
