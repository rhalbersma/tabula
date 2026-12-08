//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_CHESS_HPP
#define GAMES_CHESS_HPP

#include <tabula/board.hpp>  // board
#include <tabula/labels.hpp> // labels
#include <tabula/origin.hpp> // origin
#include <tabula/padded.hpp> // padded
#include <tabula/played.hpp> // played
#include <tabula/rect.hpp>   // rect
#include <tabula/region.hpp> // region

namespace games::chess {

using tabula::rect;

// Chess plays every square and names its squares from a1.
struct board
{
        tabula::region region;
        tabula::played played = tabula::played::all;
        tabula::origin origin = tabula::origin::bottom_left;
        tabula::labels labels = tabula::labels::algebraic;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(tabula::board<board>);

inline constexpr auto standard   = board{rect(8, 8)};
inline constexpr auto capablanca = board{rect(10, 8)};
inline constexpr auto grand      = board{rect(10, 10)};

// The paddings engines embed the board in, named by the padded width and height.
inline constexpr auto padded_10x12    = tabula::padded{.top = 2, .right = 1, .bottom = 2, .left = 1};
inline constexpr auto padded_0x88     = tabula::padded{.right = 8};
inline constexpr auto padded_15x12_33 = tabula::padded{.top = 2, .right = 4, .bottom = 2, .left = 3};
inline constexpr auto padded_15x12_34 = tabula::padded{.top = 2, .right = 3, .bottom = 2, .left = 4};
inline constexpr auto padded_15x15    = tabula::padded{.top = 4, .right = 4, .bottom = 3, .left = 3};
inline constexpr auto padded_16x12    = tabula::padded{.top = 2, .right = 4, .bottom = 2, .left = 4};
inline constexpr auto padded_16x16    = tabula::padded{.top = 4, .right = 4, .bottom = 4, .left = 4};

} // namespace games::chess

#endif // GAMES_CHESS_HPP
