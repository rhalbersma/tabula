//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_GAMES_STRATEGO_HPP
#define TABULA_GAMES_STRATEGO_HPP

#include <tabula/board.hpp>   // basic_board
#include <tabula/grids.hpp>   // rectangle
#include <tabula/lake.hpp>    // basic_lake
#include <tabula/padding.hpp> // pad_right

namespace tabula {

template<int Width, int Height, class Lake, padding Padding = pad_right(1)>
// NOLINTNEXTLINE(modernize-use-designated-initializers): MSVC 19.44 and 19.51 reject one in a dependent argument
using basic_stratego = basic_board<rectangle{Width, Height}, Lake, Padding>;

namespace stratego {

// A precursor to classic Stratego is the game L'Attaque, which is played on a 9x10 board
// with three 1x2 lakes on the 5th and 6th rows of the c, e and g files.
using l_attaque = basic_stratego<9, 10, basic_lake<"c6", "e6", "g6", "c5", "e5", "g5">>;

// Classic Stratego is played on a 10x10 board
// with two 2x2 lakes on the 5th and 6th rows of the c, d, g and h files.
using classic = basic_stratego<10, 10, basic_lake<"c6", "d6", "g6", "h6", "c5", "d5", "g5", "h5">>;

// Quick Arena is a variation from stratego.com which is played on an 8x8 board
// with two 1x2 lakes on the 4th and 5th rows of the c and f files.
using quick_arena = basic_stratego<8, 8, basic_lake<"c5", "f5", "c4", "f4">>;

} // namespace stratego
} // namespace tabula

#endif // TABULA_GAMES_STRATEGO_HPP
