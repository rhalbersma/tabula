//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_STRATEGO_HPP
#define GAMES_STRATEGO_HPP

#include <tabula/board.hpp>   // basic_board, board, no_parity
#include <tabula/padding.hpp> // pad_right
#include <tabula/region.hpp>  // rect, region

namespace games::stratego {

// A Stratego board: a rectangle with lakes cut out of its middle ranks.
struct board
{
        tabula::region region;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;

        // Stratego plays on both colours, and moves along files and ranks, which one column of padding separates.
        [[nodiscard]] explicit constexpr operator tabula::board() const noexcept
        {
                return {.region = region, .parity = tabula::no_parity, .padding = tabula::pad_right(1)};
        }
};

template<board B>
using basic_board = tabula::basic_board<tabula::board(B)>;

// L'Attaque, a precursor of Stratego, is played on a 9x10 board with three 1x2 lakes on the c, e and g files.
inline constexpr auto l_attaque = board{.region = tabula::rect(9, 10) - tabula::rect("c5", "c6") - tabula::rect("e5", "e6") - tabula::rect("g5", "g6")};

// Classic Stratego is played on a 10x10 board with two 2x2 lakes on the c and d, and on the g and h files.
inline constexpr auto classic = board{.region = tabula::rect(10, 10) - tabula::rect("c5", "d6") - tabula::rect("g5", "h6")};

// Quick Arena, from stratego.com, is played on an 8x8 board with two 1x2 lakes on the c and f files.
inline constexpr auto quick_arena = board{.region = tabula::rect(8, 8) - tabula::rect("c4", "c5") - tabula::rect("f4", "f5")};

} // namespace games::stratego

#endif // GAMES_STRATEGO_HPP
