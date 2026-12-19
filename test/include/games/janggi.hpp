//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_JANGGI_HPP
#define GAMES_JANGGI_HPP

#include <ludi/geom/board.hpp>         // board
#include <ludi/geom/embedding.hpp>     // embedding
#include <ludi/geom/labels/labels.hpp> // labels
#include <ludi/geom/origin.hpp>        // origin
#include <ludi/geom/padded.hpp>        // padded
#include <ludi/geom/played.hpp>        // played
#include <ludi/geom/rect.hpp>          // rect
#include <ludi/geom/region.hpp>        // region

namespace games::janggi {

using ludi::rect;

// Janggi plays on the points of nine files and ten ranks and names them from a1; it has no river.
struct board
{
        ludi::region region;
        ludi::played played = ludi::played::all;
        ludi::origin origin = ludi::origin::bottom_left;
        ludi::labels labels = ludi::labels::algebraic;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(ludi::board<board>);

inline constexpr auto standard = board{rect(9, 10)};

// The nine points each side's general stays within.
inline constexpr auto palace_cho = rect("d1", "f3");
inline constexpr auto palace_han = rect("d8", "f10");

// The board embedded, named by width and height: one padding file keeps an east or west step from wrapping.
inline constexpr auto embedded_10x10 = ludi::embedding(standard, ludi::padded{.right = 1});

static_assert(embedded_10x10.width() == 10 and embedded_10x10.height() == 10);

} // namespace games::janggi

#endif // GAMES_JANGGI_HPP
