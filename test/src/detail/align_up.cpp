//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/geom/detail/align_up.hpp> // align_up
#include <boost/test/unit_test.hpp>      // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK
#include <cstddef>                       // size_t
#include <cstdint>                       // uint64_t
#include <limits>                        // numeric_limits

BOOST_AUTO_TEST_SUITE(AlignUp)

BOOST_AUTO_TEST_CASE(TaikyokuShogiFillsTwentyOneWords)
{
        constexpr auto word = static_cast<std::size_t>(std::numeric_limits<std::uint64_t>::digits);
        constexpr auto area = 36UZ * 36UZ;
        static_assert(ludi::detail::align_up(area, word) / word == 21);
        static_assert(ludi::detail::align_up(word, word) == word);
        static_assert(ludi::detail::align_up(0UZ, word) == 0);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
