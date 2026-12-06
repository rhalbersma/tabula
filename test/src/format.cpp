//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/draughts.hpp>       // basic_board, nano
#include <tabula/format.hpp>        // IWYU pragma: keep; formatter
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK_EQUAL
#include <format>                   // format
#include <string>                   // string

using namespace games;

BOOST_AUTO_TEST_SUITE(Format)

BOOST_AUTO_TEST_CASE(TheDefaultLabelIsTheEmbedding)
{
        auto const bits = std::string("       0       1\n   2       3    \n       5       6\n   7       8    \n");
        BOOST_CHECK_EQUAL(std::format("{}", draughts::basic_board<draughts::nano>{}), bits);
        BOOST_CHECK_EQUAL(std::format("{:e}", draughts::basic_board<draughts::nano>{}), bits);
}

BOOST_AUTO_TEST_CASE(NumericLabelsNumberFromTheOrigin)
{
        BOOST_CHECK_EQUAL(std::format("{:n}", draughts::basic_board<draughts::nano>{}), "       1       2\n   3       4    \n       5       6\n   7       8    \n");
}

BOOST_AUTO_TEST_CASE(AlgebraicLabelsNameTheSquares)
{
        BOOST_CHECK_EQUAL(std::format("{:a}", draughts::basic_board<draughts::nano>{}), "      b4      d4\n  a3      c3    \n      b2      d2\n  a1      c1    \n");
}

BOOST_AUTO_TEST_SUITE_END()
