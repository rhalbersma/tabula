//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_DRAUGHTS_HPP
#define GAMES_DRAUGHTS_HPP

#include <tabula/board.hpp>   // basic_board, board
#include <tabula/padding.hpp> // padding, pad_right
#include <tabula/region.hpp>  // cheq, coloring, origin, rect, region

namespace games::draughts {

// A draughts board: its playable squares, one colour of a chequer, and the columns of padding a move generator needs.
struct board
{
        tabula::region region;
        char notation           = 'd';
        tabula::padding padding = tabula::pad_right(1);

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;

        [[nodiscard]] explicit constexpr operator tabula::board() const noexcept
        {
                return {.region = region, .notation = notation, .padding = padding};
        }
};

// A board counted from the upper left, as most draughts rule books number it.
[[nodiscard]] constexpr auto checker_board(int width, int height, tabula::coloring c = tabula::coloring::odd, tabula::origin o = tabula::origin::upper_L)
        -> board
{
        return {.region = tabula::cheq(width, height, c, o)};
}

template<board B>
using basic_board = tabula::basic_board<tabula::board(B)>;

inline constexpr auto nano  = checker_board(4, 4);
inline constexpr auto micro = checker_board(6, 6);

inline constexpr auto checkers = checker_board(8, 8);
inline constexpr auto latin    = checker_board(8, 8, tabula::coloring::even);

// Portuguese and Spanish draughts play on the latin board, numbered from White's lower right corner, right to left.
inline constexpr auto portuguese = checker_board(8, 8, tabula::coloring::even, tabula::origin::lower_R);

inline constexpr auto international = checker_board(10, 10);
inline constexpr auto frisian       = board{.region = checker_board(10, 10).region, .padding = tabula::pad_right(2)};
inline constexpr auto canadian      = checker_board(12, 12);
inline constexpr auto sri_lankan    = checker_board(12, 12, tabula::coloring::even);
inline constexpr auto dumm          = checker_board(14, 14);

// Rectangular boards with W = H +/- 1 or W = H +/- 2 yield a winning endgame of 3 kings vs 1 king.
inline constexpr auto spantsiretti = checker_board(10, 8);

// The rectangular boards of Ktar, whose a1 is a light square.
[[nodiscard]] constexpr auto ktar(int width, int height)
        -> board
{
        return checker_board(width, height, tabula::coloring::even);
}

// Cutting square 5, which is j10, or adding k9 to the 10x10 board yields a winning endgame of 3 kings vs 1 king.
inline constexpr auto mertens_cut_5   = board{.region = checker_board(10, 10).region - 5};
inline constexpr auto mertens_cut_j10 = board{.region = tabula::cheq(10, 10) - "j10", .notation = 'a'};
inline constexpr auto mertens_add_k9  = board{.region = tabula::cheq(10, 10) + "k9", .notation = 'a'};

// Turkish draughts moves along files and ranks, so every square is playable and squares count from a1.
inline constexpr auto turkish = tabula::board{.region = tabula::rect(8, 8), .padding = tabula::pad_right(1)};

} // namespace games::draughts

#endif // GAMES_DRAUGHTS_HPP
