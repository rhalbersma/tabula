//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/chess.hpp>             // board, standard
#include <games/draughts.hpp>          // board, international, international_sans, mertens_cut_j10, turkish
#include <games/stratego.hpp>          // board, classic, travel
#include <tabula/board.hpp>            // at, board, contains, ordinal, size
#include <tabula/labels/algebraic.hpp> // from_algebraic
#include <tabula/rect.hpp>             // rect
#include <tabula/region.hpp>           // region
#include <boost/test/unit_test.hpp>    // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <ranges>                      // iota

using namespace tabula;
using namespace games;

BOOST_AUTO_TEST_SUITE(Board)

BOOST_AUTO_TEST_CASE(EveryGameModelsABoard)
{
        static_assert(tabula::board<chess::board> and tabula::board<draughts::board> and tabula::board<stratego::board>);
        static_assert(not tabula::board<region> and not tabula::board<rect>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ABoardPlaysOnTheColourItPlays)
{
        static_assert(size(draughts::international) == 50 and size(draughts::turkish) == 64);
        static_assert(size(chess::standard) == 64 and size(stratego::classic) == 92 and size(stratego::travel) == 72);
        static_assert(contains(draughts::international, from_algebraic("a1")) and not contains(draughts::international, from_algebraic("b1")));
        static_assert(not contains(draughts::mertens_cut_j10, from_algebraic("j10")));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(OrdinalAndAtInvertEachOther)
{
        constexpr auto const& b = draughts::mertens_cut_j10;
        for (auto const n : std::views::iota(0UZ, size(b))) {
                BOOST_CHECK(contains(b, at(b, n)));
                BOOST_CHECK_EQUAL(ordinal(b, at(b, n)), n);
        }
}

BOOST_AUTO_TEST_CASE(InternationalLessEachSquareInALoop)
{
        static_assert(draughts::international_sans.size() == 50);
        static_assert(draughts::international_sans[4] == draughts::mertens_cut_j10);
        for (auto const& sans : draughts::international_sans) {
                BOOST_CHECK_EQUAL(size(sans), 49);
        }
}

BOOST_AUTO_TEST_SUITE_END()
