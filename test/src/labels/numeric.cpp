//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/battleship.hpp>            // standard
#include <games/connect_four.hpp>          // standard
#include <games/draughts.hpp>              // international, italian, mertens_cut_j10, portuguese, russian
#include <games/othello.hpp>               // standard
#include <games/shogi.hpp>                 // standard
#include <ludi/geom/board.hpp>             // at, size
#include <ludi/geom/labels/algebraic.hpp>  // from_algebraic, to_algebraic
#include <ludi/geom/labels/battleship.hpp> // from_battleship
#include <ludi/geom/labels/numeric.hpp>    // from_numeric, to_numeric
#include <ludi/geom/labels/othello.hpp>    // from_othello
#include <ludi/geom/labels/shogi.hpp>      // from_shogi
#include <ludi/geom/rect.hpp>              // rect
#include <ludi/geom/region.hpp>            // operator-
#include <boost/test/unit_test.hpp>        // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_THROW
#include <ranges>                          // iota
#include <stdexcept>                       // invalid_argument, out_of_range

using namespace ludi;
using namespace games;

BOOST_AUTO_TEST_SUITE(Numeric)

BOOST_AUTO_TEST_CASE(InternationalDraughtsNumbersFromTheTopLeft)
{
        static_assert(from_numeric(draughts::international, 1) == from_algebraic("b10"));
        static_assert(from_numeric(draughts::international, 5) == from_algebraic("j10"));
        static_assert(from_numeric(draughts::international, 46) == from_algebraic("a1"));
        static_assert(to_numeric(draughts::international, from_algebraic("a1")) == 46);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ItalianAndPortugueseNumberTheirBoardsAsTheirRuleBooks)
{
        static_assert(from_numeric(draughts::italian, 1) == from_algebraic("a8"));
        static_assert(from_numeric(draughts::italian, 4) == from_algebraic("g8"));
        static_assert(from_numeric(draughts::italian, 5) == from_algebraic("b7"));
        static_assert(from_numeric(draughts::italian, 32) == from_algebraic("h1"));
        static_assert(from_numeric(draughts::portuguese, 1) == from_algebraic("h1"));
        static_assert(from_numeric(draughts::portuguese, 4) == from_algebraic("b1"));
        static_assert(from_numeric(draughts::portuguese, 5) == from_algebraic("g2"));
        static_assert(from_numeric(draughts::portuguese, 16) == from_algebraic("a4"));
        static_assert(from_numeric(draughts::portuguese, 32) == from_algebraic("a8"));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(BattleshipNumbersFromTheCornerItNamesFirst)
{
        static_assert(from_numeric(battleship::standard, 1) == from_battleship(battleship::standard, "A1"));
        static_assert(from_numeric(battleship::standard, 10) == from_battleship(battleship::standard, "A10"));
        static_assert(from_numeric(battleship::standard, 11) == from_battleship(battleship::standard, "B1"));
        static_assert(to_numeric(battleship::standard, from_battleship(battleship::standard, "J10")) == 100);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ConnectFourNumbersFromTheBottomLeft)
{
        static_assert(from_numeric(connect_four::standard, 1) == from_algebraic("a1"));
        static_assert(from_numeric(connect_four::standard, 8) == from_algebraic("a2"));
        static_assert(to_numeric(connect_four::standard, from_algebraic("g6")) == 42);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(OthelloNumbersFromTheCornerItNamesFirst)
{
        static_assert(from_numeric(othello::standard, 1) == from_othello(othello::standard, "a1"));
        static_assert(from_numeric(othello::standard, 8) == from_othello(othello::standard, "h1"));
        static_assert(from_numeric(othello::standard, 9) == from_othello(othello::standard, "a2"));
        static_assert(to_numeric(othello::standard, from_othello(othello::standard, "h8")) == 64);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ShogiNumbersFromTheCornerItNamesFirst)
{
        static_assert(from_numeric(shogi::standard, 1) == from_shogi(shogi::standard, "1a"));
        static_assert(from_numeric(shogi::standard, 9) == from_shogi(shogi::standard, "9a"));
        static_assert(from_numeric(shogi::standard, 10) == from_shogi(shogi::standard, "1b"));
        static_assert(to_numeric(shogi::standard, from_shogi(shogi::standard, "9i")) == 81);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ALakeKeepsItsNumber)
{
        constexpr auto hole  = 32UZ;
        constexpr auto holed = draughts::board{draughts::international.region - rect(from_numeric(draughts::international, hole))};
        static_assert(to_numeric(holed, from_numeric(draughts::international, hole + 1)) == hole + 1);
        static_assert(to_numeric(draughts::mertens_cut_j10, from_algebraic("h10")) == 4);
        BOOST_CHECK_THROW(static_cast<void>(from_numeric(holed, hole)), std::out_of_range);
        BOOST_CHECK_THROW(static_cast<void>(to_numeric(holed, from_numeric(draughts::international, hole))), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(NumbersRunFromOneToTheLastPlayedSquare)
{
        BOOST_CHECK_THROW(static_cast<void>(from_numeric(draughts::international, 0)), std::out_of_range);
        BOOST_CHECK_THROW(static_cast<void>(from_numeric(draughts::international, 51)), std::out_of_range);
        BOOST_CHECK_THROW(static_cast<void>(to_numeric(draughts::international, from_algebraic("b1"))), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(NumericAndAlgebraicRoundTrip)
{
        for (auto const& b : {draughts::international, draughts::italian, draughts::portuguese, draughts::russian, draughts::mertens_cut_j10, draughts::mertens_add_k9}) {
                for (auto const n : std::views::iota(0UZ, size(b))) {
                        auto const sq = at(b, n);
                        BOOST_CHECK(from_numeric(b, to_numeric(b, sq)) == sq);
                        BOOST_CHECK(from_algebraic(to_algebraic(sq)) == sq);
                }
        }
}

BOOST_AUTO_TEST_SUITE_END()
