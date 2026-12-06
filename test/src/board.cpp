//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <tabula/board.hpp>          // basic_board
#include <tabula/dihedral.hpp>       // d8
#include <tabula/embedding.hpp>      // basic_embedding
#include <tabula/games/chess.hpp>    // board, capablanca
#include <tabula/games/draughts.hpp> // basic_draughts, international, mertens_add_k9, mertens_cut_5, mertens_cut_j10, turkish
#include <tabula/games/stratego.hpp> // classic, l_attaque
#include <tabula/lake.hpp>           // basic_lake, lake_square
#include <tabula/padding.hpp>        // padding
#include <tabula/tuple.hpp>          // all_of
#include <boost/mp11/list.hpp>       // mp_list
#include <boost/test/unit_test.hpp>  // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                 // all_of, max
#include <cstdint>                   // uint64_t
#include <limits>                    // numeric_limits
#include <ranges>                    // iota

using namespace tabula;

BOOST_AUTO_TEST_SUITE(Board)

using draughts_12x10 = basic_draughts<12, 10>;
using draughts_10x12 = basic_draughts<10, 12>;

template<class Board>
constexpr auto highest_embedded() noexcept
{
        auto highest = -1;
        for (auto const index : std::views::iota(0, Board::size)) {
                auto const [file, rank] = Board::grid.coordinates(index);
                if (auto const square = Board::square(file, rank); Board::is_valid(square)) {
                        highest = std::max(highest, Board::to_embedded(square));
                }
        }
        return highest;
}

template<auto Grid, class Lake, padding Padding, class Origin>
constexpr auto is_minimal(basic_board<Grid, Lake, Padding, Origin>) noexcept
{
        using board = basic_board<Grid, Lake, Padding, Origin>;
        return all_of(group::d8, [](auto g) {
                return board::valid_size <= basic_embedding<Grid, typename board::origin_lake, Padding, decltype(g * Origin())>::valid_size;
        });
}

using boards = boost::mp11::mp_list<draughts_12x10, draughts_10x12, draughts::international, draughts::mertens_add_k9, stratego::classic, stratego::l_attaque, chess::capablanca>;

BOOST_AUTO_TEST_CASE_TEMPLATE(TheOrientationMinimizesTheValidSize, Board, boards)
{
        static_assert(is_minimal(Board{}));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(TwelveByTenDraughtsFitsSixtyFourBits)
{
        constexpr auto word = std::numeric_limits<std::uint64_t>::digits;
        static_assert(draughts_12x10::valid_size == word);
        static_assert(draughts_10x12::valid_size == word);
        BOOST_CHECK_EQUAL(highest_embedded<draughts_12x10>(), word - 1);
        BOOST_CHECK_EQUAL(highest_embedded<draughts_10x12>(), word - 1);
}

BOOST_AUTO_TEST_CASE(InternationalDraughtsNumbersFromTheTopLeft)
{
        using board                       = draughts::international;
        constexpr auto squares_and_ghosts = 54;
        static_assert(board::valid_size == squares_and_ghosts);
        BOOST_CHECK_EQUAL(board::to_embedded(board::square(1, 9)), 0);
        BOOST_CHECK_EQUAL(board::to_embedded(board::square(0, 0)), 49);
        BOOST_CHECK_EQUAL(board::to_embedded(board::square(8, 0)), 53);
}

BOOST_AUTO_TEST_CASE(TiesNumberAsTheGameDoes)
{
        using draughts::mertens_cut_5;
        using draughts::turkish;
        BOOST_CHECK_EQUAL(mertens_cut_5::to_embedded(mertens_cut_5::square(1, 9)), 0);
        BOOST_CHECK_EQUAL(turkish::to_embedded(turkish::square(0, 0)), 0);
        BOOST_CHECK_EQUAL(stratego::classic::to_embedded(stratego::classic::square(0, 0)), 0);
}

BOOST_AUTO_TEST_CASE(TenByTwelveDraughtsTransposesOnlyToFit)
{
        static_assert(draughts_12x10::embedding::grid.width == draughts_12x10::width);
        static_assert(draughts_10x12::embedding::grid.width == draughts_10x12::height);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(NumericAndAlgebraicNotation)
{
        using draughts::international;
        BOOST_CHECK_EQUAL(international::to_numeric(international::square(1, 9)), 1);
        BOOST_CHECK_EQUAL(international::to_numeric(international::square(0, 0)), 46);
        BOOST_CHECK_EQUAL(chess::board::to_numeric(chess::board::square(0, 0)), 1);
        BOOST_CHECK_EQUAL(chess::board::to_numeric(chess::board::square(7, 7)), 64);
        BOOST_CHECK_EQUAL(international::to_algebraic(international::square(1, 9)), "b10");
        BOOST_CHECK_EQUAL(chess::board::to_algebraic(chess::board::square(7, 7)), "h8");
}

template<class Board>
constexpr auto round_trips() noexcept
{
        return std::ranges::all_of(std::views::iota(0, Board::size), [](int index) -> bool {
                auto const [file, rank] = Board::grid.coordinates(index);
                auto const square       = Board::square(file, rank);
                return not Board::is_valid(square) or (Board::from_embedded(Board::to_embedded(square)) == square and Board::from_numeric(Board::to_numeric(square)) == square and Board::from_algebraic(Board::to_algebraic(square)) == square);
        });
}

BOOST_AUTO_TEST_CASE_TEMPLATE(EmbeddedNumericAndAlgebraicRoundTrip, Board, boards)
{
        static_assert(round_trips<Board>());
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(SquaresFromEmbeddedNumericAndAlgebraic)
{
        using draughts::international;
        BOOST_CHECK(international::from_embedded(0) == international::square(1, 9));
        BOOST_CHECK(international::from_embedded(53) == international::square(8, 0));
        BOOST_CHECK(international::from_numeric(1) == international::square(1, 9));
        BOOST_CHECK(international::from_numeric(46) == international::square(0, 0));
        BOOST_CHECK(chess::board::from_numeric(64) == chess::board::square(7, 7));
        BOOST_CHECK(international::from_algebraic("b10") == international::square(1, 9));
        BOOST_CHECK(chess::board::from_algebraic("h8") == chess::board::square(7, 7));
}

BOOST_AUTO_TEST_CASE(LakesByNumberOrNameAgree)
{
        using numbered = draughts::mertens_cut_5;
        using named    = draughts::mertens_cut_j10;
        static_assert(std::ranges::all_of(std::views::iota(0, named::size), [](int index) -> bool {
                auto const [file, rank] = named::grid.coordinates(index);
                return numbered::is_valid(numbered::square(file, rank)) == named::is_valid(named::square(file, rank));
        }));
        static_assert(numbered::valid_size == named::valid_size);
        BOOST_CHECK_EQUAL(named::to_numeric(named::from_algebraic("h10")), 4);
        BOOST_CHECK(not named::is_valid(named::square(9, 9)));
}

BOOST_AUTO_TEST_CASE(ALakeKeepsItsNumber)
{
        using draughts::international;
        constexpr auto hole = 32;
        using holed         = basic_draughts<10, 10, 1, basic_lake<hole>>;
        static_assert(not holed::is_valid(international::from_numeric(hole)));
        static_assert(holed::is_valid(international::from_numeric(hole - 1)) and holed::is_valid(international::from_numeric(hole + 1)));
        BOOST_CHECK(holed::from_numeric(hole + 1) == international::from_numeric(hole + 1));
}

template<lake_square... Squares>
concept one_notation = requires { typename basic_lake<Squares...>; };

BOOST_AUTO_TEST_CASE(ALakeNamesItsSquaresInOneNotation)
{
        BOOST_CHECK((one_notation<5, 32>));
        BOOST_CHECK((one_notation<"c5", "c6">));
        BOOST_CHECK(not(one_notation<5, "j10">));
}

BOOST_AUTO_TEST_CASE(ALakeLiesOnAPlayableSquare)
{
        using draughts::international;
        static_assert(basic_lake<"j10">::is_on(international::grid));
        // j9 is inside the 10x10 bounds but a light square, so a lake there would remove nothing.
        static_assert(not basic_lake<"j9">::is_on(international::grid));
        constexpr auto last = international::grid.size();
        static_assert(basic_lake<last>::is_on(international::grid) and not basic_lake<last + 1>::is_on(international::grid));
}

BOOST_AUTO_TEST_CASE(LakesTurnWithTheBoard)
{
        constexpr auto squares_and_ghosts = 56;
        static_assert(draughts::mertens_add_k9::valid_size == squares_and_ghosts);
        BOOST_CHECK_EQUAL(highest_embedded<draughts::mertens_add_k9>(), squares_and_ghosts - 1);
}

BOOST_AUTO_TEST_SUITE_END()
