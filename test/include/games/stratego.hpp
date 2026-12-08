//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_STRATEGO_HPP
#define GAMES_STRATEGO_HPP

#include <tabula/board.hpp>  // board
#include <tabula/labels.hpp> // labels
#include <tabula/origin.hpp> // origin
#include <tabula/padded.hpp> // padded
#include <tabula/played.hpp> // played
#include <tabula/rect.hpp>   // rect
#include <tabula/region.hpp> // operator-, region

namespace games::stratego {

using tabula::rect;

// Stratego plays every square and names its squares from a1.
struct board
{
        tabula::region region;
        tabula::played played = tabula::played::all;
        tabula::origin origin = tabula::origin::bottom_left;
        tabula::labels labels = tabula::labels::algebraic;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(tabula::board<board>);

// One padding column keeps a step along a rank off the next rank.
inline constexpr auto padding = tabula::padded{.right = 1};

inline constexpr auto l_attaque   = board{rect(9, 10) - rect("c5", "c6") - rect("e5", "e6") - rect("g5", "g6")};
inline constexpr auto classic     = board{rect(10, 10) - rect("c5", "d6") - rect("g5", "h6")};
inline constexpr auto quick_arena = board{rect(8, 8) - rect("c4", "c5") - rect("f4", "f5")};

} // namespace games::stratego

#endif // GAMES_STRATEGO_HPP
