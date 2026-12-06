//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_CHESS_HPP
#define GAMES_CHESS_HPP

#include <tabula/board.hpp>   // basic_board, board
#include <tabula/padding.hpp> // padding, pad_boxed, pad_right
#include <tabula/region.hpp>  // rect

namespace games {

[[nodiscard]] constexpr auto chess_board(tabula::region region, tabula::padding padding = {})
        -> tabula::board
{
        return {.region = region, .parity = tabula::no_parity, .padding = padding, .origin = tabula::dihedral::identity};
}

// A function call rather than designated initializers, which MSVC 19.44 and 19.51 reject in a dependent argument.
template<int Width, int Height, tabula::padding Padding = tabula::padding{}>
using basic_chess = tabula::basic_board<chess_board(tabula::rect(Width, Height), Padding)>;

namespace chess {

// https://www.chessprogramming.org/8x8_Board
using board_08x08 = basic_chess<8, 8>;
using board       = board_08x08;

// https://www.chessprogramming.org/10x12_Board
using board_10x12 = basic_chess<8, 8, tabula::pad_boxed(2, 1)>;

// https://www.chessprogramming.org/0x88
using board_16x08 = basic_chess<8, 8, tabula::pad_right(8)>;
using board_0x88  = board_16x08;

// https://www.chessprogramming.org/Vector_Attacks
using board_15x12_33 = basic_chess<8, 8, tabula::padding{.top = 2, .right = 4, .bottom = 2, .left = 3}>;
using board_15x12_34 = basic_chess<8, 8, tabula::padding{.top = 2, .right = 3, .bottom = 2, .left = 4}>;
using board_15x15    = basic_chess<8, 8, tabula::padding{.top = 4, .right = 4, .bottom = 3, .left = 3}>;
using board_16x12    = basic_chess<8, 8, tabula::pad_boxed(2, 4)>;
using board_16x16    = basic_chess<8, 8, tabula::pad_boxed(4, 4)>;

// https://en.wikipedia.org/wiki/Capablanca_chess
using capablanca = basic_chess<10, 8, tabula::pad_boxed(2, 1)>;

// https://en.wikipedia.org/wiki/Grand_chess
using grand = basic_chess<10, 10, tabula::pad_boxed(2, 1)>;

} // namespace chess
} // namespace games

#endif // GAMES_CHESS_HPP
