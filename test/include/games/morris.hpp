//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_MORRIS_HPP
#define GAMES_MORRIS_HPP

#include <tabula/board.hpp>         // board
#include <tabula/embedding.hpp>     // embedding
#include <tabula/labels/labels.hpp> // labels
#include <tabula/origin.hpp>        // origin
#include <tabula/padded.hpp>        // padded
#include <tabula/played.hpp>        // played
#include <tabula/rect.hpp>          // rect
#include <tabula/region.hpp>        // operator-, region

namespace games::morris {

using tabula::rect;

// Morris plays on the points of nested squares, one per square of a grid, and names them from a1.
struct board
{
        tabula::region region;
        tabula::played played = tabula::played::all;
        tabula::origin origin = tabula::origin::bottom_left;
        tabula::labels labels = tabula::labels::algebraic;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(tabula::board<board>);

inline constexpr auto three_mens = board{rect(3, 3)};

// Two nested squares joined at their midpoints, with c3 cut as the centre no line passes through.
inline constexpr auto six_mens = board{rect(5, 5) - "b1" - "d1" - "a2" - "e2" - "c3" - "a4" - "e4" - "b5" - "d5"};

// Three nested squares joined at their midpoints, with d4 cut as the centre; morabaraba plays the same points.
inline constexpr auto nine_mens = board{rect(7, 7) - rect("b1", "c1") - rect("e1", "f1") - "c2" - "e2" - rect("a2", "a3") - rect("g2", "g3") - "b3" - "f3" - "d4" - rect("a5", "a6") - "b5" - "f5" - rect("g5", "g6") - "c6" - "e6" - rect("b7", "c7") - rect("e7", "f7")};

inline constexpr auto twelve_mens = nine_mens;
inline constexpr auto morabaraba  = nine_mens;

// Nine men's points and d4, where the middle file and rank cross; Lesotho's morabaraba plays it.
inline constexpr auto sesotho = board{nine_mens.region + "d4"};

// Nine men's morris embedded, named by width and height: one padding file keeps an east or west step from wrapping.
inline constexpr auto embedded_8x7 = tabula::embedding(nine_mens, tabula::padded{.right = 1});

static_assert(embedded_8x7.width() == 8 and embedded_8x7.height() == 7);

} // namespace games::morris

#endif // GAMES_MORRIS_HPP
