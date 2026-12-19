//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/alquerque.hpp>            // board, standard
#include <games/chess.hpp>                // board, standard
#include <games/draughts.hpp>             // board, international, international_sans, mertens_cut_j10, turkish
#include <games/janggi.hpp>               // board, standard
#include <games/morris.hpp>               // board, morabaraba, nine_mens, six_mens, three_mens
#include <games/stratego.hpp>             // board, classic, travel
#include <games/xiangqi.hpp>              // board, standard
#include <ludi/geom/board.hpp>            // at, board, contains, ordinal, size
#include <ludi/geom/labels/algebraic.hpp> // from_algebraic
#include <ludi/geom/rect.hpp>             // rect
#include <ludi/geom/region.hpp>           // region
#include <boost/test/unit_test.hpp>       // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <ranges>                         // iota

using namespace ludi;
using namespace games;

BOOST_AUTO_TEST_SUITE(Board)

BOOST_AUTO_TEST_CASE(EveryGameModelsABoard)
{
        static_assert(ludi::board<chess::board> and ludi::board<draughts::board> and ludi::board<stratego::board>);
        static_assert(ludi::board<alquerque::board> and ludi::board<morris::board> and ludi::board<xiangqi::board> and ludi::board<janggi::board>);
        static_assert(not ludi::board<region> and not ludi::board<rect>);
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

// A board on points plays every point, and a morris board only those its lines meet at.
BOOST_AUTO_TEST_CASE(ABoardOnPointsPlaysItsPoints)
{
        static_assert(size(alquerque::standard) == 25 and size(xiangqi::standard) == 90 and size(janggi::standard) == 90);
        static_assert(size(morris::three_mens) == 9 and size(morris::six_mens) == 16 and size(morris::nine_mens) == 24);
        static_assert(morris::morabaraba == morris::nine_mens);
        static_assert(contains(morris::nine_mens, from_algebraic("a1")) and contains(morris::nine_mens, from_algebraic("d3")));
        static_assert(not contains(morris::nine_mens, from_algebraic("b1")) and not contains(morris::nine_mens, from_algebraic("d4")));
        static_assert(contains(xiangqi::standard, from_algebraic("i10")) and not contains(xiangqi::standard, from_algebraic("j1")));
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
