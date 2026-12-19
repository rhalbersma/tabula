//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/battleship.hpp>           // standard
#include <games/chess.hpp>                // standard
#include <games/connect_four.hpp>         // standard
#include <games/draughts.hpp>             // nano, portuguese
#include <games/othello.hpp>              // standard
#include <games/shogi.hpp>                // minishogi
#include <ludi/geom/embedding.hpp>        // embedding
#include <ludi/geom/format.hpp>           // IWYU pragma: keep; formatter
#include <ludi/geom/labelled.hpp>         // labelled
#include <ludi/geom/labels/algebraic.hpp> // from_algebraic
#include <ludi/geom/padded.hpp>           // padded
#include <boost/test/unit_test.hpp>       // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK_EQUAL, BOOST_CHECK_THROW
#include <format>                         // format, format_error, format_parse_context, formatter, make_format_args, vformat
#include <string_view>                    // string_view
#include <type_traits>                    // remove_cvref_t

using namespace games;

BOOST_AUTO_TEST_SUITE(Format)

BOOST_AUTO_TEST_CASE(TheDefaultLabelsAreTheBoardsOwn)
{
        BOOST_CHECK_EQUAL(std::format("{}", draughts::nano), std::format("{:d}", draughts::nano));
        BOOST_CHECK_EQUAL(std::format("{}", shogi::minishogi), std::format("{:s}", shogi::minishogi));
        BOOST_CHECK_EQUAL(std::format("{}", chess::standard), std::format("{:a}", chess::standard));
}

BOOST_AUTO_TEST_CASE(AnEmbeddingPrintsItsBitsInItsOwnOrientation)
{
        BOOST_CHECK_EQUAL(std::format("{}", ludi::embedding(draughts::nano, ludi::padded{.right = 1})), "       8       9\n   5       6    \n       3       4\n   0       1    \n");
        BOOST_CHECK_EQUAL(std::format("{}", ludi::least(draughts::nano, ludi::padded{.right = 1})), "   7       8    \n       5       6\n   2       3    \n       0       1\n");
}

BOOST_AUTO_TEST_CASE(DraughtsLabelsNumberFromTheOrigin)
{
        BOOST_CHECK_EQUAL(std::format("{:d}", draughts::nano), "       1       2\n   3       4    \n       5       6\n   7       8    \n");
        auto const portuguese = std::format("{:d}", draughts::portuguese);
        BOOST_CHECK_EQUAL(portuguese.substr(portuguese.size() - 33), "       4       3       2       1\n");
}

BOOST_AUTO_TEST_CASE(ShogiLabelsCountFilesFromTheRightAndRanksFromTheTop)
{
        BOOST_CHECK_EQUAL(std::format("{:s}", shogi::minishogi), "  5a  4a  3a  2a  1a\n  5b  4b  3b  2b  1b\n  5c  4c  3c  2c  1c\n  5d  4d  3d  2d  1d\n  5e  4e  3e  2e  1e\n");
}

BOOST_AUTO_TEST_CASE(ShogiAlsoTakesAlgebraicLabelsAsWinBoardWritesThem)
{
        BOOST_CHECK_EQUAL(std::format("{:a}", shogi::minishogi).substr(0, 21), "  a5  b5  c5  d5  e5\n");
}

BOOST_AUTO_TEST_CASE(BattleshipLabelsLetterRowsFromTheTopAndNumberColumnsFromTheLeft)
{
        auto const grid = std::format("{:b}", battleship::standard);
        BOOST_CHECK_EQUAL(grid.substr(0, 41), "  A1  A2  A3  A4  A5  A6  A7  A8  A9 A10\n");
        BOOST_CHECK_EQUAL(grid.substr(grid.size() - 41), "  J1  J2  J3  J4  J5  J6  J7  J8  J9 J10\n");
}

BOOST_AUTO_TEST_CASE(ConnectFourLabelsAreAlgebraic)
{
        auto const grid = std::format("{}", connect_four::standard);
        BOOST_CHECK_EQUAL(grid.substr(0, 29), "  a6  b6  c6  d6  e6  f6  g6\n");
        BOOST_CHECK_EQUAL(grid.substr(grid.size() - 29), "  a1  b1  c1  d1  e1  f1  g1\n");
}

BOOST_AUTO_TEST_CASE(OthelloLabelsLetterColumnsFromTheLeftAndNumberRowsFromTheTop)
{
        auto const grid = std::format("{}", othello::standard);
        BOOST_CHECK_EQUAL(grid.substr(0, 33), "  a1  b1  c1  d1  e1  f1  g1  h1\n");
        BOOST_CHECK_EQUAL(grid.substr(grid.size() - 33), "  a8  b8  c8  d8  e8  f8  g8  h8\n");
        BOOST_CHECK_EQUAL(grid, std::format("{:o}", othello::standard));
}

BOOST_AUTO_TEST_CASE(AlgebraicLabelsCountFromTheBottomLeftWhereverNumberingStarts)
{
        BOOST_CHECK_EQUAL(std::format("{:a}", chess::standard).substr(0, 33), "  a8  b8  c8  d8  e8  f8  g8  h8\n");
        BOOST_CHECK_EQUAL(std::format("{:a}", draughts::nano), "      b4      d4\n  a3      c3    \n      b2      d2\n  a1      c1    \n");
}

BOOST_AUTO_TEST_CASE(ASquareFormatsInItsBoardsLabels)
{
        auto const j10 = ludi::labelled{draughts::international, ludi::from_algebraic("j10")};
        BOOST_CHECK_EQUAL(std::format("{}", j10), "5");
        BOOST_CHECK_EQUAL(std::format("{:a}", j10), "j10");
}

BOOST_AUTO_TEST_CASE(AFormatSpecIsOneLetterOfTheLabels)
{
        auto board = draughts::nano;
        BOOST_CHECK_THROW(static_cast<void>(std::vformat("{:n}", std::make_format_args(board))), std::format_error);
        BOOST_CHECK_THROW(static_cast<void>(std::vformat("{:dd}", std::make_format_args(board))), std::format_error);
}

BOOST_AUTO_TEST_CASE(ALabelledSquaresSpecIsOneLetterOfTheLabels)
{
        auto const j10 = ludi::labelled{draughts::international, ludi::from_algebraic("j10")};
        BOOST_CHECK_THROW(static_cast<void>(std::vformat("{:n}", std::make_format_args(j10))), std::format_error);
        BOOST_CHECK_THROW(static_cast<void>(std::vformat("{:dd}", std::make_format_args(j10))), std::format_error);
}

BOOST_AUTO_TEST_CASE(AnEmbeddingTakesNoSpec)
{
        auto const e = ludi::embedding(draughts::nano, ludi::padded{.right = 1});
        BOOST_CHECK_THROW(static_cast<void>(std::vformat("{:d}", std::make_format_args(e))), std::format_error);
}

// A parse context may end without the closing brace, as one handed straight to parse does.
BOOST_AUTO_TEST_CASE(AParseStopsAtTheEndOfItsContext)
{
        auto const j10 = ludi::labelled{draughts::international, ludi::from_algebraic("j10")};
        for (auto const spec : {std::string_view(), std::string_view("d")}) {
                auto board_ctx = std::format_parse_context(spec);
                BOOST_CHECK(std::formatter<std::remove_cvref_t<decltype(draughts::nano)>>().parse(board_ctx) == board_ctx.end());
                auto square_ctx = std::format_parse_context(spec);
                BOOST_CHECK(std::formatter<std::remove_cvref_t<decltype(j10)>>().parse(square_ctx) == square_ctx.end());
        }
        auto embedding_ctx = std::format_parse_context(std::string_view());
        BOOST_CHECK(std::formatter<ludi::embedding>().parse(embedding_ctx) == embedding_ctx.end());
}

BOOST_AUTO_TEST_SUITE_END()
