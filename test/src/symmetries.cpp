//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/alquerque.hpp>      // standard
#include <games/chess.hpp>          // standard
#include <games/draughts.hpp>       // board, international, italian, mertens_cut_j10
#include <games/morris.hpp>         // nine_mens, six_mens
#include <games/stratego.hpp>       // classic, travel
#include <games/xiangqi.hpp>        // standard
#include <tabula/dihedral.hpp>      // dihedral
#include <tabula/rect.hpp>          // rect
#include <tabula/symmetries.hpp>    // symmetries
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK
#include <algorithm>                // count
#include <array>                    // array
#include <utility>                  // to_underlying

using namespace tabula;
using namespace games;

BOOST_AUTO_TEST_SUITE(Symmetries)

constexpr auto holds(std::array<bool, 8> const& s, auto... ds) noexcept
{
        return std::ranges::count(s, true) == sizeof...(ds) and (s[std::to_underlying(ds)] and ...);
}

BOOST_AUTO_TEST_CASE(AChessboardHasAllEight)
{
        static_assert(std::ranges::count(symmetries(chess::standard), true) == 8);
        BOOST_CHECK(true);
}

// A mirror that swaps the colours of an even side maps the dark squares onto the light ones.
BOOST_AUTO_TEST_CASE(SquareBoardsOnPointsHaveAllEight)
{
        static_assert(std::ranges::count(symmetries(alquerque::standard), true) == 8);
        static_assert(std::ranges::count(symmetries(morris::six_mens), true) == 8 and std::ranges::count(symmetries(morris::nine_mens), true) == 8);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(XiangqiHasTheFourOfItsRectangle)
{
        static_assert(holds(symmetries(xiangqi::standard), dihedral::identity, dihedral::rotate180, dihedral::mirror_vertical, dihedral::mirror_horizontal));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ADraughtsBoardKeepsItsColour)
{
        static_assert(holds(symmetries(draughts::international), dihedral::identity, dihedral::rotate180, dihedral::mirror_diagonal, dihedral::mirror_antidiagonal));
        static_assert(holds(symmetries(draughts::italian), dihedral::identity, dihedral::rotate180, dihedral::mirror_diagonal, dihedral::mirror_antidiagonal));
        BOOST_CHECK(true);
}

// The board of three kings against one: an odd width keeps the left-right mirror, an even height loses the rest.
BOOST_AUTO_TEST_CASE(TwentyThreeByTwelveHasTwo)
{
        static_assert(holds(symmetries(draughts::board{rect(23, 12)}), dihedral::identity, dihedral::mirror_horizontal));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ACutSquareBreaksSymmetries)
{
        static_assert(holds(symmetries(draughts::mertens_cut_j10), dihedral::identity, dihedral::mirror_diagonal));
        static_assert(holds(symmetries(stratego::classic), dihedral::identity, dihedral::rotate180, dihedral::mirror_vertical, dihedral::mirror_horizontal));
        static_assert(holds(symmetries(stratego::travel), dihedral::identity, dihedral::rotate180, dihedral::mirror_vertical, dihedral::mirror_horizontal));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
