//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/draughts.hpp>          // embedded_11x10, embedded_13x10
#include <games/stratego.hpp>          // classic
#include <tabula/embedding.hpp>        // embedding
#include <tabula/index.hpp>            // index
#include <tabula/labels/algebraic.hpp> // from_algebraic
#include <tabula/padded.hpp>           // padded
#include <tabula/square.hpp>           // square
#include <boost/test/unit_test.hpp>    // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK
#include <concepts>                    // convertible_to, regular
#include <cstddef>                     // size_t
#include <ranges>                      // iota

using namespace tabula;
using namespace games;

BOOST_AUTO_TEST_SUITE(Index)

constexpr auto e11 = draughts::embedded_11x10;
constexpr auto e13 = draughts::embedded_13x10;

// Each embedding has its own index type, which no number or square converts to by accident.
static_assert(std::regular<tabula::index<e11>> and std::totally_ordered<tabula::index<e11>>);
static_assert(not std::convertible_to<tabula::index<e11>, tabula::index<e13>> and not std::convertible_to<std::size_t, tabula::index<e11>> and not std::convertible_to<square, tabula::index<e11>>);
static_assert(not std::convertible_to<tabula::index<e11>, std::size_t> and not std::convertible_to<tabula::index<e11>, square>);

BOOST_AUTO_TEST_CASE(SquaresAndIndicesConvertOnPurpose)
{
        constexpr auto a1 = from_algebraic("a1");
        static_assert(static_cast<std::size_t>(tabula::index<e11>(a1)) == e11[a1]);
        static_assert(static_cast<square>(tabula::index<e11>(a1)) == a1);
        for (auto const n : std::views::iota(0UZ, e11.size())) {
                BOOST_CHECK(tabula::index<e11>(static_cast<square>(tabula::index<e11>(n))) == tabula::index<e11>(n));
        }
}

BOOST_AUTO_TEST_CASE(IndicesOrderAsTheirNumbers)
{
        static_assert(tabula::index<e11>(2UZ) < tabula::index<e11>(3UZ) and tabula::index<e11>() == tabula::index<e11>(0UZ));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ALakesIndexNamesTheLake)
{
        constexpr auto e    = embedding(stratego::classic, padded{.right = 1});
        constexpr auto lake = from_algebraic("c5");
        static_assert(static_cast<square>(tabula::index<e>(lake)) == lake and not e.contains(static_cast<std::size_t>(tabula::index<e>(lake))));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
