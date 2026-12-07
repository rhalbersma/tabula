//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_CHESS_HPP
#define GAMES_CHESS_HPP

#include <tabula/board.hpp>   // basic_board, board, no_parity
#include <tabula/padding.hpp> // padding, pad_boxed, pad_right
#include <tabula/region.hpp>  // rect, region

namespace games::chess {

// A chess board: every square of its region is playable, and its padding suits a move generator's representation.
struct board
{
        tabula::region region   = tabula::rect(8, 8);
        tabula::padding padding = {};

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;

        // Chess plays on both colours, and names its squares from a1.
        [[nodiscard]] explicit constexpr operator tabula::board() const noexcept
        {
                return {.region = region, .parity = tabula::no_parity, .padding = padding};
        }
};

template<board B>
using basic_board = tabula::basic_board<tabula::board(B)>;

// https://www.chessprogramming.org/8x8_Board
inline constexpr auto board_08x08 = board{};
inline constexpr auto standard    = board_08x08;

// https://www.chessprogramming.org/10x12_Board
inline constexpr auto board_10x12 = board{.padding = tabula::pad_boxed(2, 1)};

// https://www.chessprogramming.org/0x88
inline constexpr auto board_16x08 = board{.padding = tabula::pad_right(8)};
inline constexpr auto board_0x88  = board_16x08;

// https://www.chessprogramming.org/Vector_Attacks
inline constexpr auto board_15x12_33 = board{.padding = {.top = 2, .right = 4, .bottom = 2, .left = 3}};
inline constexpr auto board_15x12_34 = board{.padding = {.top = 2, .right = 3, .bottom = 2, .left = 4}};
inline constexpr auto board_15x15    = board{.padding = {.top = 4, .right = 4, .bottom = 3, .left = 3}};
inline constexpr auto board_16x12    = board{.padding = tabula::pad_boxed(2, 4)};
inline constexpr auto board_16x16    = board{.padding = tabula::pad_boxed(4, 4)};

// https://en.wikipedia.org/wiki/Capablanca_chess
inline constexpr auto capablanca = board{.region = tabula::rect(10, 8), .padding = tabula::pad_boxed(2, 1)};

// https://en.wikipedia.org/wiki/Grand_chess
inline constexpr auto grand = board{.region = tabula::rect(10, 10), .padding = tabula::pad_boxed(2, 1)};

} // namespace games::chess

#endif // GAMES_CHESS_HPP
