//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/battleship.hpp>     // standard
#include <games/chess.hpp>          // basic_board, standard
#include <games/draughts.hpp>       // basic_board, nano, portuguese
#include <games/shogi.hpp>          // minishogi
#include <tabula/board.hpp>         // basic_board
#include <tabula/format.hpp>        // IWYU pragma: keep; formatter
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK_EQUAL, BOOST_CHECK_THROW
#include <format>                   // format, format_error, make_format_args, vformat

using namespace games;

BOOST_AUTO_TEST_SUITE(Format)

BOOST_AUTO_TEST_CASE(TheDefaultLabelIsTheBoardsOwnNotation)
{
        BOOST_CHECK_EQUAL(std::format("{}", draughts::basic_board<draughts::nano>{}), std::format("{:d}", draughts::basic_board<draughts::nano>{}));
        BOOST_CHECK_EQUAL(std::format("{:n}", tabula::basic_board<shogi::minishogi>{}), std::format("{:s}", tabula::basic_board<shogi::minishogi>{}));
        BOOST_CHECK_EQUAL(std::format("{}", chess::basic_board<chess::standard>{}), std::format("{:a}", chess::basic_board<chess::standard>{}));
}

BOOST_AUTO_TEST_CASE(EmbeddedLabelsAreTheBits)
{
        BOOST_CHECK_EQUAL(std::format("{:e}", draughts::basic_board<draughts::nano>{}), "       0       1\n   2       3    \n       5       6\n   7       8    \n");
}

BOOST_AUTO_TEST_CASE(DraughtsLabelsNumberFromTheOrigin)
{
        BOOST_CHECK_EQUAL(std::format("{:d}", draughts::basic_board<draughts::nano>{}), "       1       2\n   3       4    \n       5       6\n   7       8    \n");
        auto const portuguese = std::format("{:d}", draughts::basic_board<draughts::portuguese>{});
        BOOST_CHECK_EQUAL(portuguese.substr(portuguese.size() - 33), "       4       3       2       1\n");
}

BOOST_AUTO_TEST_CASE(ShogiLabelsCountFilesFromTheRightAndRanksFromTheTop)
{
        BOOST_CHECK_EQUAL(std::format("{:s}", tabula::basic_board<shogi::minishogi>{}), "  5a  4a  3a  2a  1a\n  5b  4b  3b  2b  1b\n  5c  4c  3c  2c  1c\n  5d  4d  3d  2d  1d\n  5e  4e  3e  2e  1e\n");
}

BOOST_AUTO_TEST_CASE(ShogiAlsoTakesAlgebraicLabelsAsWinBoardWritesThem)
{
        BOOST_CHECK_EQUAL(std::format("{:a}", tabula::basic_board<shogi::minishogi>{}).substr(0, 21), "  a5  b5  c5  d5  e5\n");
}

BOOST_AUTO_TEST_CASE(BattleshipLabelsLetterRowsFromTheTopAndNumberColumnsFromTheLeft)
{
        auto const grid = std::format("{:b}", tabula::basic_board<battleship::standard>{});
        BOOST_CHECK_EQUAL(grid.substr(0, 41), "  A1  A2  A3  A4  A5  A6  A7  A8  A9 A10\n");
        BOOST_CHECK_EQUAL(grid.substr(grid.size() - 41), "  J1  J2  J3  J4  J5  J6  J7  J8  J9 J10\n");
}

BOOST_AUTO_TEST_CASE(EachNotationKeepsToItsBoards)
{
        auto chess    = chess::basic_board<chess::standard>{};
        auto draughts = draughts::basic_board<draughts::nano>{};
        BOOST_CHECK_THROW(static_cast<void>(std::vformat("{:d}", std::make_format_args(chess))), std::format_error);
        BOOST_CHECK_THROW(static_cast<void>(std::vformat("{:s}", std::make_format_args(draughts))), std::format_error);
        BOOST_CHECK_THROW(static_cast<void>(std::vformat("{:b}", std::make_format_args(draughts))), std::format_error);
}

BOOST_AUTO_TEST_CASE(AlgebraicLabelsCountFromTheLowerLeftWhereverNumberingStarts)
{
        BOOST_CHECK_EQUAL(std::format("{:a}", chess::basic_board<chess::standard>{}).substr(0, 33), "  a8  b8  c8  d8  e8  f8  g8  h8\n");
        BOOST_CHECK_EQUAL(std::format("{:a}", draughts::basic_board<draughts::nano>{}), "      b4      d4\n  a3      c3    \n      b2      d2\n  a1      c1    \n");
}

BOOST_AUTO_TEST_SUITE_END()
