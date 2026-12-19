//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_ALQUERQUE_HPP
#define GAMES_ALQUERQUE_HPP

#include <ludi/geom/board.hpp>         // board
#include <ludi/geom/embedding.hpp>     // embedding
#include <ludi/geom/labels/labels.hpp> // labels
#include <ludi/geom/origin.hpp>        // origin
#include <ludi/geom/padded.hpp>        // padded
#include <ludi/geom/played.hpp>        // played
#include <ludi/geom/rect.hpp>          // rect
#include <ludi/geom/region.hpp>        // region

namespace games::alquerque {

using ludi::rect;

// Alquerque plays on every point of its grid and names them from a1; diagonals join only the points of one colour.
struct board
{
        ludi::region region;
        ludi::played played = ludi::played::all;
        ludi::origin origin = ludi::origin::bottom_left;
        ludi::labels labels = ludi::labels::algebraic;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(ludi::board<board>);

inline constexpr auto standard = board{rect(5, 5)};

// Alquerque embedded, named by width and height: one padding file keeps a diagonal step from wrapping.
inline constexpr auto embedded_6x5 = ludi::embedding(standard, ludi::padded{.right = 1});

static_assert(embedded_6x5.width() == 6 and embedded_6x5.height() == 5);

} // namespace games::alquerque

#endif // GAMES_ALQUERQUE_HPP
