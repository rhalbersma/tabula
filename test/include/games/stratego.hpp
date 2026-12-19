//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_STRATEGO_HPP
#define GAMES_STRATEGO_HPP

#include <ludi/geom/board.hpp>         // board
#include <ludi/geom/labels/labels.hpp> // labels
#include <ludi/geom/origin.hpp>        // origin
#include <ludi/geom/played.hpp>        // played
#include <ludi/geom/rect.hpp>          // rect
#include <ludi/geom/region.hpp>        // operator-, region

namespace games::stratego {

using ludi::rect;

// Stratego plays every square and names its squares from a1.
struct board
{
        ludi::region region;
        ludi::played played = ludi::played::all;
        ludi::origin origin = ludi::origin::bottom_left;
        ludi::labels labels = ludi::labels::algebraic;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(ludi::board<board>);

inline constexpr auto l_attaque   = board{rect(9, 10) - rect("c5", "c6") - rect("e5", "e6") - rect("g5", "g6")};
inline constexpr auto classic     = board{rect(10, 10) - rect("c5", "d6") - rect("g5", "h6")};
inline constexpr auto quick_arena = board{rect(8, 8) - rect("c4", "c5") - rect("f4", "f5")};
inline constexpr auto travel      = board{rect(10, 8) - rect("c4", "d5") - rect("g4", "h5")};

} // namespace games::stratego

#endif // GAMES_STRATEGO_HPP
