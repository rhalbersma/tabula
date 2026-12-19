//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/battleship.hpp>            // standard
#include <games/othello.hpp>               // standard
#include <games/shogi.hpp>                 // minishogi, standard
#include <ludi/geom/board.hpp>             // at, size
#include <ludi/geom/labels/algebraic.hpp>  // from_algebraic, to_algebraic
#include <ludi/geom/labels/battleship.hpp> // from_battleship, to_battleship
#include <ludi/geom/labels/othello.hpp>    // from_othello, to_othello
#include <ludi/geom/labels/shogi.hpp>      // from_shogi, to_shogi
#include <ludi/geom/square.hpp>            // square
#include <boost/test/unit_test.hpp>        // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_THROW
#include <ranges>                          // iota
#include <stdexcept>                       // invalid_argument, out_of_range

using namespace ludi;
using namespace games;

BOOST_AUTO_TEST_SUITE(Labels)

BOOST_AUTO_TEST_CASE(AlgebraicNamesCountFromTheBottomLeft)
{
        static_assert(to_algebraic(square{.file = 7, .rank = 7}) == "h8");
        static_assert(from_algebraic("b10") == square{.file = 1, .rank = 9});
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ShogiNamesCountFilesFromTheRightAndRanksFromTheTop)
{
        static_assert(to_shogi(shogi::standard, from_algebraic("a9")) == "9a");
        static_assert(to_shogi(shogi::standard, from_algebraic("c3")) == "7g");
        static_assert(from_shogi(shogi::minishogi, "1e") == from_algebraic("e1"));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(BattleshipNamesLetterRowsFromTheTopAndNumberColumnsFromTheLeft)
{
        static_assert(to_battleship(battleship::standard, from_algebraic("a10")) == "A1");
        static_assert(to_battleship(battleship::standard, from_algebraic("j1")) == "J10");
        static_assert(from_battleship(battleship::standard, "B7") == from_algebraic("g9"));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(OthelloNamesLetterColumnsFromTheLeftAndNumberRowsFromTheTop)
{
        static_assert(to_othello(othello::standard, from_algebraic("a8")) == "a1");
        static_assert(to_othello(othello::standard, from_algebraic("h1")) == "h8");
        static_assert(from_othello(othello::standard, "d3") == from_algebraic("d6"));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(EveryLabelRoundTrips)
{
        for (auto const n : std::views::iota(0UZ, size(shogi::standard))) {
                auto const sq = at(shogi::standard, n);
                BOOST_CHECK(from_shogi(shogi::standard, to_shogi(shogi::standard, sq)) == sq);
        }
        for (auto const n : std::views::iota(0UZ, size(battleship::standard))) {
                auto const sq = at(battleship::standard, n);
                BOOST_CHECK(from_battleship(battleship::standard, to_battleship(battleship::standard, sq)) == sq);
        }
        for (auto const n : std::views::iota(0UZ, size(othello::standard))) {
                auto const sq = at(othello::standard, n);
                BOOST_CHECK(from_othello(othello::standard, to_othello(othello::standard, sq)) == sq);
        }
}

BOOST_AUTO_TEST_CASE(AnAlgebraicNameLettersItsFileFromAToZ)
{
        BOOST_CHECK_THROW(static_cast<void>(from_algebraic("")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(from_algebraic("A1")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(from_algebraic("{1")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(to_algebraic(square{.file = -1, .rank = 0})), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(to_algebraic(square{.file = 26, .rank = 0})), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(ANameNumbersFromOneInDecimalDigits)
{
        BOOST_CHECK_THROW(static_cast<void>(from_algebraic("a-1")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(from_algebraic("a1b")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(to_algebraic(square{.file = 0, .rank = -1})), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(EachLabelTakesItsOwnLetters)
{
        BOOST_CHECK_THROW(static_cast<void>(from_battleship(battleship::standard, "")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(from_battleship(battleship::standard, "@1")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(from_battleship(battleship::standard, "b7")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(from_othello(othello::standard, "")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(from_othello(othello::standard, "D3")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(from_othello(othello::standard, "{3")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(from_shogi(shogi::standard, "")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(from_shogi(shogi::standard, "7F")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(from_shogi(shogi::standard, "7{")), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(ABoardHasNoSquarePastItsLast)
{
        BOOST_CHECK_THROW(static_cast<void>(at(shogi::minishogi, size(shogi::minishogi))), std::out_of_range);
}

BOOST_AUTO_TEST_SUITE_END()
