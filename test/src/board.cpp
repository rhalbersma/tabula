//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/chess.hpp>          // basic_board, capablanca, standard
#include <games/draughts.hpp>       // basic_board, board, international, italian, mertens_add_k9, mertens_cut_5, mertens_cut_j10, portuguese, turkish
#include <games/stratego.hpp>       // basic_board, classic, l_attaque
#include <tabula/board.hpp>         // basic_board, board
#include <tabula/dihedral.hpp>      // d8
#include <tabula/embedding.hpp>     // basic_embedding
#include <tabula/padding.hpp>       // pad_right
#include <tabula/region.hpp>        // cheq, coloring, origin, rect, region
#include <tabula/tuple.hpp>         // all_of
#include <boost/mp11/list.hpp>      // mp_list
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                // all_of, max
#include <concepts>                 // same_as
#include <cstdint>                  // uint64_t
#include <limits>                   // numeric_limits
#include <ranges>                   // iota
#include <stdexcept>                // invalid_argument, length_error, out_of_range

using namespace tabula;
using namespace games;

BOOST_AUTO_TEST_SUITE(Board)

using draughts_12x10 = draughts::basic_board<draughts::board{.region = cheq(12, 10)}>;
using draughts_10x12 = draughts::basic_board<draughts::board{.region = cheq(10, 12)}>;
using international  = draughts::basic_board<draughts::international>;
using mertens_cut_5  = draughts::basic_board<draughts::mertens_cut_5>;
using mertens_add_k9 = draughts::basic_board<draughts::mertens_add_k9>;
using turkish        = basic_board<draughts::turkish>;
using chess_board    = chess::basic_board<chess::standard>;
using capablanca     = chess::basic_board<chess::capablanca>;
using classic        = stratego::basic_board<stratego::classic>;
using l_attaque      = stratego::basic_board<stratego::l_attaque>;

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

template<class Board>
constexpr auto is_minimal() noexcept
{
        return all_of(group::d8, [](auto g) {
                return Board::valid_size <= basic_embedding<Board::grid, typename Board::embedding::lake_type, Board::spec.padding, decltype(g)>::valid_size;
        });
}

using boards = boost::mp11::mp_list<draughts_12x10, draughts_10x12, international, mertens_add_k9, classic, l_attaque, capablanca>;

BOOST_AUTO_TEST_CASE_TEMPLATE(TheOrientationMinimizesTheValidSize, Board, boards)
{
        static_assert(is_minimal<Board>());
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
        using board                       = international;
        constexpr auto squares_and_ghosts = 54;
        static_assert(board::valid_size == squares_and_ghosts);
        BOOST_CHECK_EQUAL(board::to_embedded(board::square(1, 9)), 0);
        BOOST_CHECK_EQUAL(board::to_embedded(board::square(0, 0)), 49);
        BOOST_CHECK_EQUAL(board::to_embedded(board::square(8, 0)), 53);
}

BOOST_AUTO_TEST_CASE(TiesNumberAsTheGameDoes)
{
        BOOST_CHECK_EQUAL(mertens_cut_5::to_embedded(mertens_cut_5::square(1, 9)), 0);
        BOOST_CHECK_EQUAL(turkish::to_embedded(turkish::square(0, 0)), 0);
        BOOST_CHECK_EQUAL(classic::to_embedded(classic::square(0, 0)), 0);
}

BOOST_AUTO_TEST_CASE(TenByTwelveDraughtsTransposesOnlyToFit)
{
        static_assert(draughts_12x10::embedding::grid.width == draughts_12x10::width);
        static_assert(draughts_10x12::embedding::grid.width == draughts_10x12::height);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(NumericAndAlgebraicNotation)
{
        BOOST_CHECK_EQUAL(international::to_numeric(international::square(1, 9)), 1);
        BOOST_CHECK_EQUAL(international::to_numeric(international::square(0, 0)), 46);
        BOOST_CHECK_EQUAL(international::to_algebraic(international::square(1, 9)), "b10");
        BOOST_CHECK_EQUAL(chess_board::to_algebraic(chess_board::square(7, 7)), "h8");
}

template<class Board>
constexpr auto round_trips() noexcept
{
        return std::ranges::all_of(std::views::iota(0, Board::size), [](int index) -> bool {
                auto const [file, rank]        = Board::grid.coordinates(index);
                auto const square              = Board::square(file, rank);
                auto const numeric_round_trips = [=] -> bool {
                        if constexpr (Board::is_chequered) {
                                return Board::from_numeric(Board::to_numeric(square)) == square;
                        } else {
                                return true;
                        }
                };
                return not Board::is_valid(square) or (Board::from_embedded(Board::to_embedded(square)) == square and numeric_round_trips() and Board::from_algebraic(Board::to_algebraic(square)) == square);
        });
}

BOOST_AUTO_TEST_CASE_TEMPLATE(EmbeddedNumericAndAlgebraicRoundTrip, Board, boards)
{
        static_assert(round_trips<Board>());
        BOOST_CHECK(true);
}

template<class Board>
concept has_draughts_numbering = requires { Board::to_numeric(Board::square(0, 0)); };

template<class Board>
concept has_shogi_notation = requires { Board::to_shogi(Board::square(0, 0)); };

BOOST_AUTO_TEST_CASE(OnlyAChequeredBoardHasDraughtsNumbering)
{
        static_assert(has_draughts_numbering<international> and not has_shogi_notation<international>);
        static_assert(has_shogi_notation<chess_board> and not has_draughts_numbering<chess_board>);
        BOOST_CHECK_THROW(static_cast<void>(rect(8, 8) - 1), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(SquaresFromEmbeddedNumericAndAlgebraic)
{
        BOOST_CHECK(international::from_embedded(0) == international::square(1, 9));
        BOOST_CHECK(international::from_embedded(53) == international::square(8, 0));
        BOOST_CHECK(international::from_numeric(1) == international::square(1, 9));
        BOOST_CHECK(international::from_numeric(46) == international::square(0, 0));
        BOOST_CHECK(international::from_algebraic("b10") == international::square(1, 9));
        BOOST_CHECK(chess_board::from_algebraic("h8") == chess_board::square(7, 7));
}

BOOST_AUTO_TEST_CASE(LakesByNumberOrNameAgree)
{
        using numbered = mertens_cut_5;
        using named    = draughts::basic_board<draughts::mertens_cut_j10>;
        static_assert(std::ranges::all_of(std::views::iota(0, named::size), [](int index) -> bool {
                auto const [file, rank] = named::grid.coordinates(index);
                return numbered::is_valid(numbered::square(file, rank)) == named::is_valid(named::square(file, rank));
        }));
        static_assert(numbered::valid_size == named::valid_size);
        BOOST_CHECK_EQUAL(named::to_numeric(named::from_algebraic("h10")), 4);
        BOOST_CHECK(not named::is_valid(named::square(9, 9)));
}

constexpr auto ten_by_ten = draughts::international.region;
constexpr auto j10        = 5;
constexpr auto hole       = 32;

BOOST_AUTO_TEST_CASE(ALakeKeepsItsNumber)
{
        using holed = draughts::basic_board<draughts::board{.region = ten_by_ten - hole}>;
        static_assert(not holed::is_valid(international::from_numeric(hole)));
        static_assert(holed::is_valid(international::from_numeric(hole - 1)) and holed::is_valid(international::from_numeric(hole + 1)));
        BOOST_CHECK(holed::from_numeric(hole + 1) == international::from_numeric(hole + 1));
}

BOOST_AUTO_TEST_CASE(ARegionCutsNumbersFromItsBlockOrWorksInAreas)
{
        static_assert((ten_by_ten - j10 - hole).is_well_formed());
        static_assert((ten_by_ten - "c5" - rect("f5", "g6")).is_well_formed());
        BOOST_CHECK_THROW(static_cast<void>(ten_by_ten - j10 - "j10"), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(ten_by_ten - "j10" - j10), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(ten_by_ten + "k9" - j10), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(ANumberCutsTheSquareItCountsToFromTheOrigin)
{
        static_assert(draughts::mertens_cut_5.region.terms[1] == draughts::mertens_cut_j10.region.terms[1]);
        static_assert((draughts::italian.region - 1).terms[1].area == rect("a8", "a8"));
        static_assert((draughts::portuguese.region - 1).terms[1].area == rect("h1", "h1"));
        constexpr auto last_of_white_fourth_rank = 16;
        static_assert((draughts::portuguese.region - last_of_white_fourth_rank).terms[1].area == rect("a4", "a4"));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ANameInARegionIsAlgebraicWhereverTheNumberingStarts)
{
        static_assert((draughts::portuguese.region - "h1").terms[1] == (draughts::portuguese.region - 1).terms[1]);
        static_assert((draughts::italian.region - "a8").terms[1] == (draughts::italian.region - 1).terms[1]);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ARegionAddsBlocksAndNamedSquaresFromA1)
{
        static_assert((ten_by_ten + "k9").is_well_formed());
        static_assert((ten_by_ten + "k9").width() == international::width + 1 and (ten_by_ten + "k9").height() == international::height);
        static_assert(not region(rect("c3", "h8")).is_well_formed());
        static_assert(not region(rect("d6", "c5")).is_well_formed());
        BOOST_CHECK(true);
}

constexpr auto adds = [](auto lhs, auto rhs) -> bool { return requires { lhs + rhs; }; };
constexpr auto cuts = [](auto lhs, auto rhs) -> bool { return requires { lhs - rhs; }; };

BOOST_AUTO_TEST_CASE(ANumberOnlyCutsAndACharacterIsNoNumber)
{
        static_assert(cuts(ten_by_ten, j10) and not adds(ten_by_ten, j10));
        static_assert(not cuts(ten_by_ten, 'j'));
        BOOST_CHECK_THROW(static_cast<void>(ten_by_ten - 0), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(ARegionHoldsFourTerms)
{
        static_assert(stratego::l_attaque.region.size == region::capacity);
        BOOST_CHECK_THROW(static_cast<void>(stratego::l_attaque.region - "a1"), std::length_error);
}

BOOST_AUTO_TEST_CASE(ASizeIsTheBlockBetweenItsCorners)
{
        static_assert(rect(2, 2) == rect("a1", "b2"));
        static_assert((ten_by_ten - rect(2, 2)) == (ten_by_ten - rect("a1", "b2")));
        constexpr auto files_and_ranks = 8;
        static_assert(std::same_as<basic_board<board{.region = rect(files_and_ranks, files_and_ranks)}>, basic_board<board{.region = rect("a1", "h8")}>>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ALakeLiesOnAPlayableSquare)
{
        static_assert((ten_by_ten - "j10").is_on(international::grid));
        // j9 is inside the 10x10 bounds but a light square, so a lake there would remove nothing.
        static_assert(not(ten_by_ten - "j9").is_on(international::grid));
        constexpr auto last = international::grid.size();
        static_assert((ten_by_ten - last).is_on(international::grid));
        BOOST_CHECK_THROW(static_cast<void>(ten_by_ten - (last + 1)), std::out_of_range);
}

BOOST_AUTO_TEST_CASE(EqualSpecsShareTheirTables)
{
        using spelled = basic_board<board{.region = cheq(10, 10, coloring::odd, origin::upper_L), .notation = 'd', .padding = pad_right(1)}>;
        static_assert(std::same_as<spelled, international>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ItalianAndPortugueseNumberTheirBoardsAsTheirRuleBooks)
{
        using italian    = draughts::basic_board<draughts::italian>;
        using portuguese = draughts::basic_board<draughts::portuguese>;
        BOOST_CHECK(italian::from_numeric(1) == italian::from_algebraic("a8"));
        BOOST_CHECK(italian::from_numeric(4) == italian::from_algebraic("g8"));
        BOOST_CHECK(italian::from_numeric(5) == italian::from_algebraic("b7"));
        BOOST_CHECK(italian::from_numeric(32) == italian::from_algebraic("h1"));
        BOOST_CHECK(portuguese::from_numeric(1) == portuguese::from_algebraic("h1"));
        BOOST_CHECK(portuguese::from_numeric(4) == portuguese::from_algebraic("b1"));
        BOOST_CHECK(portuguese::from_numeric(5) == portuguese::from_algebraic("g2"));
        BOOST_CHECK(portuguese::from_numeric(32) == portuguese::from_algebraic("a8"));
        BOOST_CHECK_EQUAL(portuguese::to_algebraic(portuguese::from_numeric(16)), "a4");
        static_assert(portuguese::valid_size == italian::valid_size);
}

BOOST_AUTO_TEST_CASE(EveryBoardHasAColoring)
{
        static_assert(chess_board::coloring == coloring::none and turkish::coloring == coloring::none);
        static_assert(chess_board::padded_coloring == coloring::none);
        static_assert(international::coloring == coloring::odd and draughts::basic_board<draughts::italian>::coloring == coloring::even);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(AnUncolouredChequerIsARect)
{
        BOOST_CHECK_THROW(cheq(8, 8, coloring::none), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(LakesTurnWithTheBoard)
{
        constexpr auto squares_and_ghosts = 56;
        static_assert(mertens_add_k9::valid_size == squares_and_ghosts);
        BOOST_CHECK_EQUAL(highest_embedded<mertens_add_k9>(), squares_and_ghosts - 1);
}

BOOST_AUTO_TEST_SUITE_END()
