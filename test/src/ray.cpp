//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/chess.hpp>          // basic_board, board_0x88, standard
#include <games/draughts.hpp>       // basic_board, frisian, international, mertens_cut_5
#include <games/stratego.hpp>       // basic_board, classic
#include <tabula/compass.hpp>       // basic_compass
#include <tabula/grids.hpp>         // basic_compass for chequer and rectangle
#include <tabula/ray.hpp>           // rays
#include <boost/mp11/list.hpp>      // mp_list
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                // equal
#include <array>                    // array
#include <cstddef>                  // size_t
#include <iterator>                 // size
#include <ranges>                   // iota

using namespace tabula;
using namespace games;

BOOST_AUTO_TEST_SUITE(Ray)

template<class Board>
constexpr auto ray_of(auto from, std::size_t direction) noexcept -> auto const&
{
        return rays<Board::spec>[direction][static_cast<std::size_t>(Board::to_embedded(from))];
}

using chess_board   = chess::basic_board<chess::standard>;
using international = draughts::basic_board<draughts::international>;
using classic       = stratego::basic_board<stratego::classic>;

using boards = boost::mp11::mp_list<chess_board, chess::basic_board<chess::board_0x88>, international, draughts::basic_board<draughts::frisian>, draughts::basic_board<draughts::mertens_cut_5>, classic>;

// Each step adds the direction's stride, so a slider's targets are its origin shifted the same way on every board.
BOOST_AUTO_TEST_CASE_TEMPLATE(EveryStepShiftsByTheStride, Board, boards)
{
        using compass = basic_compass<Board::grid>;
        for (auto const index : std::views::iota(0, Board::size)) {
                auto const [file, rank] = Board::grid.coordinates(index);
                auto const from         = Board::square(file, rank);
                if (not Board::is_valid(from)) {
                        continue;
                }
                for (auto const direction : std::views::iota(0UZ, std::size(compass::directions))) {
                        auto previous = Board::to_embedded(from);
                        for (auto const bit : ray_of<Board>(from, direction)) {
                                BOOST_CHECK_EQUAL(bit - previous, Board::strides[direction]);
                                previous = bit;
                        }
                }
        }
}

// The ray ends where the next step leaves the board or enters a lake, never earlier.
BOOST_AUTO_TEST_CASE_TEMPLATE(TheRayStopsAtTheFirstInvalidSquare, Board, boards)
{
        using compass = basic_compass<Board::grid>;
        for (auto const index : std::views::iota(0, Board::size)) {
                auto const [file, rank] = Board::grid.coordinates(index);
                auto const from         = Board::square(file, rank);
                if (not Board::is_valid(from)) {
                        continue;
                }
                for (auto const direction : std::views::iota(0UZ, std::size(compass::directions))) {
                        auto const step   = compass::directions[direction];
                        auto const length = static_cast<int>(ray_of<Board>(from, direction).size());
                        BOOST_CHECK(not Board::is_valid(from + (length + 1) * step));
                }
        }
}

BOOST_AUTO_TEST_CASE(ARookOnACornerSeesSevenSquaresAlongEachEdge)
{
        using board   = chess_board;
        using compass = basic_compass<board::grid>;
        auto const a1 = board::square(0, 0);
        BOOST_CHECK_EQUAL(ray_of<board>(a1, compass::N).size(), 7);
        BOOST_CHECK_EQUAL(ray_of<board>(a1, compass::E).size(), 7);
        BOOST_CHECK(ray_of<board>(a1, compass::S).empty());
        BOOST_CHECK(ray_of<board>(a1, compass::W).empty());
}

BOOST_AUTO_TEST_CASE(ABishopRunsNearestFirst)
{
        using board         = chess_board;
        using compass       = basic_compass<board::grid>;
        auto const d4       = board::square(3, 3);
        auto const ne       = ray_of<board>(d4, compass::NE);
        auto const expected = std::array{board::to_embedded(board::square(4, 4)), board::to_embedded(board::square(5, 5)), board::to_embedded(board::square(6, 6)), board::to_embedded(board::square(7, 7))};
        BOOST_CHECK(std::ranges::equal(ne, expected));
}

BOOST_AUTO_TEST_CASE(AScoutStopsAtTheLake)
{
        using compass    = basic_compass<classic::grid>;
        auto const c1    = classic::square(2, 0);
        auto const c4    = classic::square(2, 3);
        auto const north = ray_of<classic>(c1, compass::N);
        BOOST_CHECK_EQUAL(north.size(), 3);
        BOOST_CHECK_EQUAL(north.back(), classic::to_embedded(c4));
}

BOOST_AUTO_TEST_CASE(ADraughtsKingSeesTheLongDiagonal)
{
        using compass = basic_compass<international::grid>;
        auto const a1 = international::square(0, 0);
        BOOST_CHECK_EQUAL(ray_of<international>(a1, compass::NE).size(), 9);
}

BOOST_AUTO_TEST_SUITE_END()
