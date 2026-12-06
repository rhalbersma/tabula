//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_DRAUGHTS_HPP
#define GAMES_DRAUGHTS_HPP

#include <tabula/board.hpp>    // basic_board, board
#include <tabula/dihedral.hpp> // dihedral
#include <tabula/padding.hpp>  // padding, pad_right
#include <tabula/region.hpp>   // rect, region

namespace games {

// Draughts numbers its squares from the top left, so its origin flips the board.
[[nodiscard]] constexpr auto draughts_board(tabula::region region, int parity = 1, tabula::padding padding = tabula::pad_right(1))
        -> tabula::board
{
        return {.region = region, .parity = parity, .padding = padding, .origin = tabula::dihedral::mirror_vertical};
}

template<int Width, int Height, int Parity = 1>
using basic_draughts = tabula::basic_board<draughts_board(tabula::rect(Width, Height), Parity)>;

namespace draughts {

using nano  = basic_draughts<4, 4>;
using micro = basic_draughts<6, 6>;

using checkers = basic_draughts<8, 8>;
using latin    = basic_draughts<8, 8, 0>;

using international = basic_draughts<10, 10>;
using frisian       = tabula::basic_board<draughts_board(tabula::rect(10, 10), 1, tabula::pad_right(2))>;
using canadian      = basic_draughts<12, 12>;
using sri_lankan    = basic_draughts<12, 12, 0>;
using dumm          = basic_draughts<14, 14>;

// Rectangular boards with W = H +/- 1 or W = H +/- 2 yield a winning endgame of 3 kings vs 1 king.
using spantsiretti = basic_draughts<10, 8>;

template<int Width, int Height>
using ktar = basic_draughts<Width, Height, 0>;

// Removing square 5, which is j10, or adding square k9 to the 10x10 board yields a winning endgame of 3 kings vs 1 king.
using mertens_cut_5   = tabula::basic_board<draughts_board(tabula::rect(10, 10) - 5)>;
using mertens_cut_j10 = tabula::basic_board<draughts_board(tabula::rect(10, 10) - "j10")>;
using mertens_add_k9  = tabula::basic_board<draughts_board(tabula::rect(10, 10) + "k9")>;

using turkish = tabula::basic_board<tabula::board{.region = tabula::rect(8, 8), .parity = tabula::no_parity, .padding = tabula::pad_right(1), .origin = tabula::dihedral::identity}>;

} // namespace draughts
} // namespace games

#endif // GAMES_DRAUGHTS_HPP
