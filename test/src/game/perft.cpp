//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/connect_four.hpp>   // state, transition
#include <tabula/game/perft.hpp>    // divide, perft
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <array>                    // array
#include <cstddef>                  // size_t
#include <numeric>                  // accumulate
#include <ranges>                   // iota

using namespace tabula;
using namespace games;

BOOST_AUTO_TEST_SUITE(GamePerft)

// OEIS A212693: the first line of four is possible at ply 7, where the count drops below a power of seven.
BOOST_AUTO_TEST_CASE(ConnectFourMatchesTheKnownCounts)
{
        constexpr auto t        = connect_four::transition{};
        constexpr auto expected = std::array<std::size_t, 9>{1, 7, 49, 343, 2'401, 16'807, 117'649, 823'536, 5'673'234};
        static_assert(perft(t, connect_four::state{}, 2) == expected[2]);
        for (auto const depth : std::views::iota(0UZ, expected.size())) {
                BOOST_CHECK_EQUAL(perft(t, connect_four::state{}, depth), expected[depth]);
        }
}

BOOST_AUTO_TEST_CASE(DivideSplitsPerftByTheFirstAction)
{
        constexpr auto t     = connect_four::transition{};
        auto const subtotals = divide(t, connect_four::state{}, 4);
        BOOST_CHECK_EQUAL(subtotals.size(), 7);
        for (auto file = 0; auto const& [action, leaves] : subtotals) {
                BOOST_CHECK_EQUAL(action, file++);
                BOOST_CHECK_EQUAL(leaves, 343);
        }
        auto const total = std::accumulate(subtotals.begin(), subtotals.end(), 0UZ, [](std::size_t sum, auto const& entry) -> std::size_t { return sum + entry.second; });
        BOOST_CHECK_EQUAL(total, perft(t, connect_four::state{}, 4));
        BOOST_CHECK(divide(t, connect_four::state{}, 0).empty());
}

BOOST_AUTO_TEST_SUITE_END()
