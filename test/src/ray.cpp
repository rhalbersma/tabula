//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/chess.hpp>             // embedded_16x8, embedded_8x8, standard
#include <games/draughts.hpp>          // checkers, embedded_11x10, embedded_13x10, international, italian, mertens_cut_j10, portuguese
#include <games/stratego.hpp>          // classic
#include <tabula/compass.hpp>          // compass
#include <tabula/dihedral.hpp>         // apply
#include <tabula/embedding.hpp>        // embedding, orientation
#include <tabula/labels/algebraic.hpp> // from_algebraic
#include <tabula/padded.hpp>           // padded
#include <tabula/ray.hpp>              // rays
#include <tabula/square.hpp>           // square
#include <tabula/vector.hpp>           // vector
#include <boost/test/unit_test.hpp>    // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                   // equal, find
#include <array>                       // array
#include <cstddef>                     // ptrdiff_t, size_t
#include <ranges>                      // iota
#include <utility>                     // to_underlying

using namespace tabula;
using namespace games;

BOOST_AUTO_TEST_SUITE(Ray)

template<embedding E>
constexpr auto ray_of(square from, compass c) noexcept -> auto const&
{
        return rays<E>[std::to_underlying(c)][E.index(from)];
}

// Each step adds the direction's stride, and the ray ends where the next step leaves the embedding.
template<embedding E>
constexpr auto steps_by_the_stride() noexcept
{
        constexpr auto bounds = E.region.bounding_rect();
        for (auto const n : std::views::iota(0UZ, bounds.size())) {
                auto const from = bounds[n];
                if (not E.contains(from)) {
                        continue;
                }
                for (auto const d : std::views::iota(0UZ, 8UZ)) {
                        auto previous = static_cast<std::ptrdiff_t>(E.index(from));
                        for (auto const bit : rays<E>[d][E.index(from)]) {
                                if (static_cast<std::ptrdiff_t>(bit) - previous != E.strides()[d]) {
                                        return false;
                                }
                                previous = static_cast<std::ptrdiff_t>(bit);
                        }
                        auto const length = static_cast<int>(rays<E>[d][E.index(from)].size());
                        if (E.contains(from + ((length + 1) * E.directions()[d]))) {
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
        constexpr auto expected = std::array{e.index(from_algebraic("e5")), e.index(from_algebraic("f6")), e.index(from_algebraic("g7")), e.index(from_algebraic("h8"))};
        BOOST_CHECK((std::ranges::equal(ray_of<e>(from_algebraic("d4"), compass::NE), expected)));
}

BOOST_AUTO_TEST_CASE(AScoutStopsAtTheLake)
{
        constexpr auto e     = embedding(stratego::classic, padded{.right = 1});
        constexpr auto north = ray_of<e>(from_algebraic("c1"), compass::N);
        BOOST_CHECK_EQUAL(north.size(), 3);
        BOOST_CHECK_EQUAL(north.back(), e.index(from_algebraic("c4")));
}

BOOST_AUTO_TEST_CASE(ADraughtsKingSeesTheLongDiagonal)
{
        constexpr auto const& b = draughts::international;
        constexpr auto pad      = padded{.right = 1};
        constexpr auto e        = embedding(b, pad);
        constexpr auto a1       = apply(orientation(b, pad), b.region.bounding_rect(), from_algebraic("a1"));
        constexpr auto ne       = apply(orientation(b, pad), vector{.file = 1, .rank = 1});
        constexpr auto steps    = e.directions();
        constexpr auto image    = std::ranges::find(steps, ne) - steps.begin();
        BOOST_CHECK_EQUAL((rays<e>[static_cast<std::size_t>(image)][e.index(a1)].size()), 9);
}

BOOST_AUTO_TEST_CASE(EightByEightChequersShareTheirRays)
{
        BOOST_CHECK(&rays<embedding(draughts::checkers, padded{.right = 1})> == &rays<embedding(draughts::italian, padded{.right = 1})>);
        BOOST_CHECK(&rays<embedding(draughts::checkers, padded{.right = 1})> == &rays<embedding(draughts::portuguese, padded{.right = 1})>);
}

BOOST_AUTO_TEST_SUITE_END()
