//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/chess.hpp>                // embedded_10x12
#include <games/draughts.hpp>             // board, embedded_11x10, embedded_13x10, international
#include <ludi/geom/compass.hpp>          // compass
#include <ludi/geom/embedding.hpp>        // embedding, least
#include <ludi/geom/index.hpp>            // index
#include <ludi/geom/labels/algebraic.hpp> // from_algebraic
#include <ludi/geom/padded.hpp>           // padded
#include <ludi/geom/rect.hpp>             // rect
#include <ludi/geom/square.hpp>           // square
#include <ludi/geom/step.hpp>             // step
#include <boost/test/unit_test.hpp>       // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK
#include <algorithm>                      // all_of
#include <cstddef>                        // size_t
#include <ranges>                         // iota

using namespace ludi;
using namespace games;

BOOST_AUTO_TEST_SUITE(Step)

// A step on an index lands where the step on its square does, for every square whose step stays on the board.
template<embedding E, compass D, int N>
constexpr auto agrees() noexcept
{
        auto const bounds = E.region.bounding_rect();
        return std::ranges::all_of(std::views::iota(0UZ, bounds.size()), [&](std::size_t n) noexcept -> bool {
                auto const sq = bounds[n];
                auto const to = step<D, N>(E, sq);
                return not(E.contains(sq) and E.contains(to)) or step<D, N>(ludi::index<E>(sq)) == ludi::index<E>(to);
        });
}

template<embedding E>
constexpr auto agrees_everywhere() noexcept
{
        return agrees<E, compass::NE, 1>() and agrees<E, compass::NW, 1>() and agrees<E, compass::SE, 1>() and agrees<E, compass::SW, 1>() and agrees<E, compass::NE, 2>() and agrees<E, compass::SW, -1>() and agrees<E, compass::SE, -2>() and agrees<E, compass::N, 1>() and agrees<E, compass::E, 1>() and agrees<E, compass::W, 2>();
}

BOOST_AUTO_TEST_CASE(StepsOnSquaresAndIndicesAgree)
{
        static_assert(agrees_everywhere<draughts::embedded_11x10>());
        static_assert(agrees_everywhere<draughts::embedded_13x10>());
        static_assert(agrees_everywhere<least(draughts::international, padded{.right = 1})>());
        static_assert(agrees_everywhere<least(draughts::board{rect(10, 12)}, padded{.right = 1})>());
        static_assert(agrees_everywhere<chess::embedded_10x12>());
        BOOST_CHECK(true);
}

// On a chequer an orthogonal step crosses the square of the colour not played.
BOOST_AUTO_TEST_CASE(AChequersOrthogonalStepSkipsASquare)
{
        constexpr auto e = draughts::embedded_13x10;
        static_assert(step<compass::E>(e, from_algebraic("a1")) == from_algebraic("c1"));
        static_assert(step<compass::N, 2>(e, from_algebraic("a1")) == from_algebraic("a5"));
        static_assert(step<compass::E>(ludi::index<e>(from_algebraic("a1"))) == ludi::index<e>(from_algebraic("c1")));
        BOOST_CHECK(true);
}

// A step past the edge of a padded board lands on the padding, which is no square.
BOOST_AUTO_TEST_CASE(AStepOffAPaddedBoardLandsOnPadding)
{
        constexpr auto e  = draughts::embedded_11x10;
        constexpr auto to = step<compass::NE>(ludi::index<e>(from_algebraic("j2")));
        static_assert(static_cast<square>(to) == square{.file = 10, .rank = 2} and not e.contains(static_cast<std::size_t>(to)));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
