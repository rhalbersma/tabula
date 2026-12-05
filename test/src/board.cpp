//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <tabula/board.hpp>          // basic_board
#include <tabula/dihedral.hpp>       // d8
#include <tabula/embedding.hpp>      // basic_embedding
#include <tabula/games/chess.hpp>    // board, capablanca
#include <tabula/games/draughts.hpp> // basic_draughts, international, mertens_add_k9, mertens_cut_j10, turkish
#include <tabula/games/stratego.hpp> // classic, l_attaque
#include <tabula/padding.hpp>        // padding
#include <tabula/tuple.hpp>          // all_of
#include <boost/mp11/list.hpp>       // mp_list
#include <boost/test/unit_test.hpp>  // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                 // max
#include <ranges>                    // iota

using namespace tabula;

BOOST_AUTO_TEST_SUITE(Board)

using draughts_12x10 = basic_draughts<12, 10>;
using draughts_10x12 = basic_draughts<10, 12>;

template<class Board>
constexpr auto highest_embedding() noexcept
{
        auto highest = -1;
        for (auto index : std::views::iota(0, Board::size)) {
                auto const [file, rank] = Board::grid.coordinates(index);
                if (auto const square = Board::square(file, rank); Board::is_valid(square)) {
                        highest = std::max(highest, Board::embedding(square));
                }
        }
        return highest;
}

template<auto Grid, class Lake, padding Padding, class Origin>
constexpr auto is_minimal(basic_board<Grid, Lake, Padding, Origin>) noexcept
{
        return all_of(group::d8, [](auto g) {
                return basic_board<Grid, Lake, Padding, Origin>::valid_size <= basic_embedding<Grid, Lake, Padding, decltype(g * Origin())>::valid_size;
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
        static_assert(draughts_12x10::valid_size == 64);
        static_assert(draughts_10x12::valid_size == 64);
        BOOST_CHECK_EQUAL(highest_embedding<draughts_12x10>(), 63);
        BOOST_CHECK_EQUAL(highest_embedding<draughts_10x12>(), 63);
}

BOOST_AUTO_TEST_CASE(InternationalDraughtsNumbersFromTheTopLeft)
{
        using board = draughts::international;
        static_assert(board::valid_size == 54);
        BOOST_CHECK_EQUAL(board::embedding(board::square(1, 9)), 0);
        BOOST_CHECK_EQUAL(board::embedding(board::square(0, 0)), 49);
        BOOST_CHECK_EQUAL(board::embedding(board::square(8, 0)), 53);
}

BOOST_AUTO_TEST_CASE(TiesNumberAsTheGameDoes)
{
        using draughts::mertens_cut_j10;
        using draughts::turkish;
        BOOST_CHECK_EQUAL(mertens_cut_j10::embedding(mertens_cut_j10::square(1, 9)), 0);
        BOOST_CHECK_EQUAL(turkish::embedding(turkish::square(0, 0)), 0);
        BOOST_CHECK_EQUAL(stratego::classic::embedding(stratego::classic::square(0, 0)), 0);
}

BOOST_AUTO_TEST_CASE(TenByTwelveDraughtsTransposesOnlyToFit)
{
        static_assert(draughts_12x10::embedding_type::grid.width == 12);
        static_assert(draughts_10x12::embedding_type::grid.width == 12);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(NumericAndAlgebraicNotation)
{
        using draughts::international;
        BOOST_CHECK_EQUAL(international::numeric(international::square(1, 9)), 1);
        BOOST_CHECK_EQUAL(international::numeric(international::square(0, 0)), 46);
        BOOST_CHECK_EQUAL(chess::board::numeric(chess::board::square(0, 0)), 1);
        BOOST_CHECK_EQUAL(chess::board::numeric(chess::board::square(7, 7)), 64);
        BOOST_CHECK_EQUAL(international::algebraic(international::square(1, 9)), "b10");
        BOOST_CHECK_EQUAL(chess::board::algebraic(chess::board::square(7, 7)), "h8");
}

BOOST_AUTO_TEST_CASE(LakesTurnWithTheBoard)
{
        static_assert(draughts::mertens_add_k9::valid_size == 56);
        BOOST_CHECK_EQUAL(highest_embedding<draughts::mertens_add_k9>(), 55);
}

BOOST_AUTO_TEST_SUITE_END()
