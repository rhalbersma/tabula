//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_STRATEGO_HPP
#define GAMES_STRATEGO_HPP

#include <tabula/board.hpp>   // basic_board, board
#include <tabula/padding.hpp> // pad_right
#include <tabula/region.hpp>  // rect, region

namespace games {

[[nodiscard]] constexpr auto stratego_board(tabula::region region)
        -> tabula::board
{
        return {.region = region, .parity = tabula::no_parity, .padding = tabula::pad_right(1), .origin = tabula::dihedral::identity};
}

namespace stratego {

// L'Attaque, a precursor of Stratego, is played on a 9x10 board with three 1x2 lakes on the c, e and g files.
using l_attaque = tabula::basic_board<stratego_board(tabula::rect(9, 10) - tabula::rect("c5", "c6") - tabula::rect("e5", "e6") - tabula::rect("g5", "g6"))>;

// Classic Stratego is played on a 10x10 board with two 2x2 lakes on the c and d, and on the g and h files.
using classic = tabula::basic_board<stratego_board(tabula::rect(10, 10) - tabula::rect("c5", "d6") - tabula::rect("g5", "h6"))>;

// Quick Arena, from stratego.com, is played on an 8x8 board with two 1x2 lakes on the c and f files.
using quick_arena = tabula::basic_board<stratego_board(tabula::rect(8, 8) - tabula::rect("c4", "c5") - tabula::rect("f4", "f5"))>;

} // namespace stratego
} // namespace games

#endif // GAMES_STRATEGO_HPP
