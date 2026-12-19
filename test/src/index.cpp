//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/draughts.hpp>             // embedded_11x10, embedded_13x10
#include <games/stratego.hpp>             // classic
#include <ludi/geom/embedding.hpp>        // embedding
#include <ludi/geom/index.hpp>            // index
#include <ludi/geom/labels/algebraic.hpp> // from_algebraic
#include <ludi/geom/padded.hpp>           // padded
#include <ludi/geom/square.hpp>           // square
#include <boost/test/unit_test.hpp>       // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK
#include <concepts>                       // convertible_to, regular
#include <cstddef>                        // size_t
#include <ranges>                         // iota

using namespace ludi;
using namespace games;

BOOST_AUTO_TEST_SUITE(Index)

constexpr auto e11 = draughts::embedded_11x10;
constexpr auto e13 = draughts::embedded_13x10;

// Each embedding has its own index type, which no number or square converts to by accident.
static_assert(std::regular<ludi::index<e11>> and std::totally_ordered<ludi::index<e11>>);
static_assert(not std::convertible_to<ludi::index<e11>, ludi::index<e13>> and not std::convertible_to<std::size_t, ludi::index<e11>> and not std::convertible_to<square, ludi::index<e11>>);
static_assert(not std::convertible_to<ludi::index<e11>, std::size_t> and not std::convertible_to<ludi::index<e11>, square>);

BOOST_AUTO_TEST_CASE(SquaresAndIndicesConvertOnPurpose)
{
        constexpr auto a1 = from_algebraic("a1");
        static_assert(static_cast<std::size_t>(ludi::index<e11>(a1)) == e11[a1]);
        static_assert(static_cast<square>(ludi::index<e11>(a1)) == a1);
        for (auto const n : std::views::iota(0UZ, e11.size())) {
                BOOST_CHECK(ludi::index<e11>(static_cast<square>(ludi::index<e11>(n))) == ludi::index<e11>(n));
        }
}

BOOST_AUTO_TEST_CASE(IndicesOrderAsTheirNumbers)
{
        static_assert(ludi::index<e11>(2UZ) < ludi::index<e11>(3UZ) and ludi::index<e11>() == ludi::index<e11>(0UZ));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ALakesIndexNamesTheLake)
{
        constexpr auto e    = embedding(stratego::classic, padded{.right = 1});
        constexpr auto lake = from_algebraic("c5");
        static_assert(static_cast<square>(ludi::index<e>(lake)) == lake and not e.contains(static_cast<std::size_t>(ludi::index<e>(lake))));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
