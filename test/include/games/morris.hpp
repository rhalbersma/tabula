//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_MORRIS_HPP
#define GAMES_MORRIS_HPP

#include <ludi/geom/board.hpp>         // board
#include <ludi/geom/embedding.hpp>     // embedding
#include <ludi/geom/labels/labels.hpp> // labels
#include <ludi/geom/origin.hpp>        // origin
#include <ludi/geom/padded.hpp>        // padded
#include <ludi/geom/played.hpp>        // played
#include <ludi/geom/rect.hpp>          // rect
#include <ludi/geom/region.hpp>        // operator-, region

namespace games::morris {

using ludi::rect;

// Morris plays on the points of nested squares, one per square of a grid, and names them from a1.
struct board
{
        ludi::region region;
        ludi::played played = ludi::played::all;
        ludi::origin origin = ludi::origin::bottom_left;
        ludi::labels labels = ludi::labels::algebraic;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(ludi::board<board>);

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
inline constexpr auto embedded_8x7 = ludi::embedding(nine_mens, ludi::padded{.right = 1});

static_assert(embedded_8x7.width() == 8 and embedded_8x7.height() == 7);

} // namespace games::morris

#endif // GAMES_MORRIS_HPP
