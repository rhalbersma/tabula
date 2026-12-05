//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <tabula/board.hpp>          // basic_board
#include <tabula/embedding.hpp>      // basic_embedding
#include <tabula/games/chess.hpp>    // capablanca
#include <tabula/games/draughts.hpp> // basic_draughts, international, mertens_add_k9, mertens_cut_j10, turkish
#include <tabula/games/stratego.hpp> // classic, l_attaque
#include <tabula/padding.hpp>        // padding
#include <tabula/tuple.hpp>          // all_of, tuple_c
#include <boost/mp11/list.hpp>       // mp_list
#include <boost/test/unit_test.hpp>  // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK
#include <algorithm>                 // max
#include <ranges>                    // iota

using namespace tabula;

BOOST_AUTO_TEST_SUITE(Board)

template<class Board>
constexpr auto highest_embedded() noexcept
{
        auto highest = -1;
        for (auto index : std::views::iota(0, Board::size)) {
                auto const [file, rank] = Board::grid.coordinates(index);
                if (auto const square = Board::square(file, rank); Board::is_valid(square)) {
                        highest = std::max(highest, Board::embedded(square));
                }
        }
        return highest;
}

template<auto Grid, class Lake, padding Padding>
constexpr auto is_minimal(basic_board<Grid, Lake, Padding>) noexcept
{
        return all_of(tuple_c<int, 0, 1, 2, 3, 4, 5, 6, 7>, [](auto orientation) {
                return basic_board<Grid, Lake, Padding>::valid_size <= basic_embedding<Grid, Lake, Padding, orientation>::valid_size;
        });
}

using boards = boost::mp11::mp_list<basic_draughts<12, 10>, basic_draughts<10, 12>, draughts::international, draughts::mertens_add_k9, stratego::classic, stratego::l_attaque, chess::capablanca>;

BOOST_AUTO_TEST_CASE_TEMPLATE(TheOrientationMinimizesTheValidSize, Board, boards)
{
        static_assert(is_minimal(Board{}));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(TwelveByTenDraughtsFitsSixtyFourBits)
{
        static_assert(basic_draughts<12, 10>::valid_size == 64);
        static_assert(basic_draughts<10, 12>::valid_size == 64);
        static_assert(highest_embedded<basic_draughts<12, 10>>() == 63);
        static_assert(highest_embedded<basic_draughts<10, 12>>() == 63);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(InternationalDraughtsNumbersFromTheTopLeft)
{
        using board = draughts::international;
        static_assert(board::min == 0);
        static_assert(board::valid_size == 54);
        static_assert(board::embedded(board::square(1, 9)) == 0);
        static_assert(board::embedded(board::square(0, 0)) == 49);
        static_assert(board::embedded(board::square(8, 0)) == 53);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(TiesNumberAsTheGameDoes)
{
        using draughts::mertens_cut_j10;
        using draughts::turkish;
        static_assert(mertens_cut_j10::min == 0 and mertens_cut_j10::embedded(mertens_cut_j10::square(1, 9)) == 0);
        static_assert(turkish::min == 0 and turkish::embedded(turkish::square(0, 0)) == 0);
        static_assert(stratego::classic::min == 0 and stratego::classic::embedded(stratego::classic::square(0, 0)) == 0);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(TenByTwelveDraughtsTransposesOnlyToFit)
{
        static_assert(basic_draughts<12, 10>::min == 0);
        static_assert(basic_draughts<10, 12>::min == 4);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(LakesTurnWithTheBoard)
{
        static_assert(draughts::mertens_add_k9::valid_size == 56);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
