//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/geom/labels/algebraic.hpp> // from_algebraic
#include <ludi/geom/rect.hpp>             // rect
#include <ludi/geom/square.hpp>           // operator+
#include <ludi/geom/vector.hpp>           // vector
#include <boost/test/unit_test.hpp>       // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_THROW
#include <concepts>                       // regular
#include <ranges>                         // iota
#include <stdexcept>                      // invalid_argument

using namespace ludi;

BOOST_AUTO_TEST_SUITE(Rect)

BOOST_AUTO_TEST_CASE(ASizeIsTheBlockBetweenItsCorners)
{
        static_assert(std::regular<rect>);
        static_assert(rect(2, 2) == rect("a1", "b2"));
        static_assert(rect("j10") == rect(from_algebraic("j10")));
        static_assert(rect(10, 8).width() == 10 and rect(10, 8).height() == 8 and rect(10, 8).size() == 80);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(TheDefaultRectIsEmpty)
{
        static_assert(rect().empty() and rect().width() == 0 and rect().height() == 0);
        static_assert(rect("d6", "c5").empty());
        static_assert(rect().united(rect(3, 3)) == rect(3, 3));
        static_assert(rect("c5", "d6").united(rect("g5", "h6")) == rect("c5", "h6"));
        BOOST_CHECK(rect(8, 0).empty() and not rect(8, 1).empty());
        BOOST_CHECK(rect(3, 3).united(rect()) == rect(3, 3));
}

BOOST_AUTO_TEST_CASE(CornersOutOfOrderAreRejected)
{
        BOOST_CHECK_THROW(static_cast<void>(rect("e6", "c5")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(rect(-1, 8)), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(rect(8, -1)), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(TheOffsetIsInsideAndTheEndIsNot)
{
        constexpr auto block = rect("c5", "d6");
        static_assert(block.offset == from_algebraic("c5") and block.extent == vector{.file = 2, .rank = 2});
        static_assert(block.contains(from_algebraic("c5")) and block.contains(from_algebraic("d6")));
        static_assert(not block.contains(from_algebraic("b5")) and not block.contains(from_algebraic("c4")));
        static_assert(not block.contains(from_algebraic("e6")) and not block.contains(from_algebraic("d7")));
        static_assert(not block.contains(block.offset + block.extent));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(IndexAndSubscriptInvertEachOther)
{
        constexpr auto block = rect("c5", "h8");
        for (auto const n : std::views::iota(0UZ, block.size())) {
                BOOST_CHECK(block.contains(block[n]));
                BOOST_CHECK_EQUAL(block.index(block[n]), n);
        }
}

BOOST_AUTO_TEST_CASE(ANameIsAFileLetterAndARankFromOne)
{
        BOOST_CHECK_THROW(static_cast<void>(rect("J10")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(rect("j0")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(rect("j010")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(rect("j")), std::invalid_argument);
}

BOOST_AUTO_TEST_SUITE_END()
