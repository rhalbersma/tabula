//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/chess.hpp>                // embedded_16x8, embedded_8x8, standard
#include <games/draughts.hpp>             // embedded_11x10, embedded_13x10, international, mertens_cut_j10
#include <games/stratego.hpp>             // classic
#include <ludi/geom/compass.hpp>          // compass
#include <ludi/geom/dihedral.hpp>         // dihedral
#include <ludi/geom/embedding.hpp>        // embedding, least
#include <ludi/geom/labels/algebraic.hpp> // from_algebraic
#include <ludi/geom/padded.hpp>           // padded
#include <ludi/geom/ray.hpp>              // rays
#include <ludi/geom/square.hpp>           // square
#include <boost/test/unit_test.hpp>       // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                      // equal
#include <array>                          // array
#include <cstddef>                        // ptrdiff_t
#include <ranges>                         // iota
#include <utility>                        // to_underlying

using namespace ludi;
using namespace games;

BOOST_AUTO_TEST_SUITE(Ray)

template<embedding E>
constexpr auto ray_of(square from, compass c) noexcept -> auto const&
{
        return rays<E>[std::to_underlying(c)][E[from]];
}

// Each step adds the direction's stride, and the ray ends where the next step leaves the embedding.
template<embedding E>
constexpr auto steps_by_the_stride() noexcept
{
        constexpr auto bounds     = E.region.bounding_rect();
        constexpr auto strides    = E.strides();
        constexpr auto directions = E.directions();
        for (auto const n : std::views::iota(0UZ, bounds.size())) {
                auto const from = bounds[n];
                if (not E.contains(from)) {
                        continue;
                }
                for (auto const d : std::views::iota(0UZ, 8UZ)) {
                        auto previous = static_cast<std::ptrdiff_t>(E[from]);
                        for (auto const bit : rays<E>[d][E[from]]) {
                                if (static_cast<std::ptrdiff_t>(bit) - previous != strides[d]) {
                                        return false;
                                }
                                previous = static_cast<std::ptrdiff_t>(bit);
                        }
                        auto const length = static_cast<int>(rays<E>[d][E[from]].size());
                        if (E.contains(from + ((length + 1) * directions[d]))) {
                                return false;
                        }
                }
        }
        return true;
}

BOOST_AUTO_TEST_CASE(EveryStepShiftsByTheStrideUpToTheFirstMissingSquare)
{
        static_assert(steps_by_the_stride<chess::embedded_8x8>());
        static_assert(steps_by_the_stride<chess::embedded_16x8>());
        static_assert(steps_by_the_stride<draughts::embedded_11x10>());
        static_assert(steps_by_the_stride<draughts::embedded_13x10>());
        static_assert(steps_by_the_stride<embedding(draughts::mertens_cut_j10, padded{.right = 1})>());
        static_assert(steps_by_the_stride<embedding(stratego::classic, padded{.right = 1})>());
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ARookOnACornerSeesSevenSquaresAlongEachEdge)
{
        constexpr auto e  = embedding(chess::standard);
        constexpr auto a1 = from_algebraic("a1");
        BOOST_CHECK_EQUAL((ray_of<e>(a1, compass::N).size()), 7);
        BOOST_CHECK_EQUAL((ray_of<e>(a1, compass::E).size()), 7);
        BOOST_CHECK((ray_of<e>(a1, compass::S).empty()));
        BOOST_CHECK((ray_of<e>(a1, compass::W).empty()));
}

BOOST_AUTO_TEST_CASE(ABishopRunsNearestFirst)
{
        constexpr auto e        = embedding(chess::standard);
        constexpr auto expected = std::array{e[from_algebraic("e5")], e[from_algebraic("f6")], e[from_algebraic("g7")], e[from_algebraic("h8")]};
        BOOST_CHECK((std::ranges::equal(ray_of<e>(from_algebraic("d4"), compass::NE), expected)));
}

BOOST_AUTO_TEST_CASE(AScoutStopsAtTheLake)
{
        constexpr auto e     = embedding(stratego::classic, padded{.right = 1});
        constexpr auto north = ray_of<e>(from_algebraic("c1"), compass::N);
        BOOST_CHECK_EQUAL(north.size(), 3);
        BOOST_CHECK_EQUAL(north.back(), e[from_algebraic("c4")]);
}

BOOST_AUTO_TEST_CASE(ADraughtsKingSeesTheLongDiagonal)
{
        constexpr auto e = draughts::embedded_11x10;
        BOOST_CHECK_EQUAL((ray_of<e>(from_algebraic("a1"), compass::NE).size()), 9);
}

// A ray keeps the board's direction, whichever orientation the bits are laid out in.
BOOST_AUTO_TEST_CASE(RaysAnswerInTheBoardsFrame)
{
        constexpr auto e = least(draughts::international, padded{.right = 1});
        static_assert(e.orientation != dihedral::identity);
        BOOST_CHECK_EQUAL((ray_of<e>(from_algebraic("a1"), compass::NE).size()), 9);
        BOOST_CHECK((ray_of<e>(from_algebraic("a1"), compass::SW).empty()));
        BOOST_CHECK_EQUAL((ray_of<e>(from_algebraic("j2"), compass::NW).back()), e[from_algebraic("b10")]);
}

BOOST_AUTO_TEST_SUITE_END()
