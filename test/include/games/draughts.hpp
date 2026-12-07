//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_DRAUGHTS_HPP
#define GAMES_DRAUGHTS_HPP

#include <tabula/board.hpp>    // basic_board, board, chequered_board, parity
#include <tabula/dihedral.hpp> // dihedral
#include <tabula/padding.hpp>  // padding, pad_right
#include <tabula/region.hpp>   // rect, region

namespace games::draughts {

// A draughts board: its playable squares, the colour of a1, and the columns of padding a move generator needs.
struct board
{
        tabula::region region;
        tabula::parity parity   = tabula::parity::odd;
        tabula::padding padding = tabula::pad_right(1);

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;

        // Draughts numbers its squares from the top left, so its origin flips the board.
        [[nodiscard]] explicit constexpr operator tabula::chequered_board() const noexcept
        {
                return {.region = region, .parity = parity, .padding = padding, .origin = tabula::dihedral::mirror_vertical};
        }
};

template<board B>
using basic_board = tabula::basic_board<tabula::chequered_board(B)>;

inline constexpr auto nano  = board{.region = tabula::rect(4, 4)};
inline constexpr auto micro = board{.region = tabula::rect(6, 6)};

inline constexpr auto checkers = board{.region = tabula::rect(8, 8)};
inline constexpr auto latin    = board{.region = tabula::rect(8, 8), .parity = tabula::parity::even};

inline constexpr auto international = board{.region = tabula::rect(10, 10)};
inline constexpr auto frisian       = board{.region = tabula::rect(10, 10), .padding = tabula::pad_right(2)};
inline constexpr auto canadian      = board{.region = tabula::rect(12, 12)};
inline constexpr auto sri_lankan    = board{.region = tabula::rect(12, 12), .parity = tabula::parity::even};
inline constexpr auto dumm          = board{.region = tabula::rect(14, 14)};

// Rectangular boards with W = H +/- 1 or W = H +/- 2 yield a winning endgame of 3 kings vs 1 king.
inline constexpr auto spantsiretti = board{.region = tabula::rect(10, 8)};

// The rectangular boards of Ktar, whose a1 is a light square.
[[nodiscard]] constexpr auto ktar(int width, int height)
        -> board
{
        return {.region = tabula::rect(width, height), .parity = tabula::parity::even};
}

// Cutting square 5, which is j10, or adding k9 to the 10x10 board yields a winning endgame of 3 kings vs 1 king.
inline constexpr auto mertens_cut_5   = board{.region = tabula::rect(10, 10) - 5};
inline constexpr auto mertens_cut_j10 = board{.region = tabula::rect(10, 10) - "j10"};
inline constexpr auto mertens_add_k9  = board{.region = tabula::rect(10, 10) + "k9"};

// Turkish draughts moves along files and ranks, so every square is playable and squares count from a1.
inline constexpr auto turkish = tabula::board{.region = tabula::rect(8, 8), .padding = tabula::pad_right(1)};

} // namespace games::draughts

#endif // GAMES_DRAUGHTS_HPP
