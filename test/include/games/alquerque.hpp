//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_ALQUERQUE_HPP
#define GAMES_ALQUERQUE_HPP

#include <tabula/board.hpp>         // board
#include <tabula/embedding.hpp>     // embedding
#include <tabula/labels/labels.hpp> // labels
#include <tabula/origin.hpp>        // origin
#include <tabula/padded.hpp>        // padded
#include <tabula/played.hpp>        // played
#include <tabula/rect.hpp>          // rect
#include <tabula/region.hpp>        // region

namespace games::alquerque {

using tabula::rect;

// Alquerque plays on every point of its grid and names them from a1; diagonals join only the points of one colour.
struct board
{
        tabula::region region;
        tabula::played played = tabula::played::all;
        tabula::origin origin = tabula::origin::bottom_left;
        tabula::labels labels = tabula::labels::algebraic;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(tabula::board<board>);

inline constexpr auto standard = board{rect(5, 5)};

// Alquerque embedded, named by width and height: one padding file keeps a diagonal step from wrapping.
inline constexpr auto embedded_6x5 = tabula::embedding(standard, tabula::padded{.right = 1});

static_assert(embedded_6x5.width() == 6 and embedded_6x5.height() == 5);

} // namespace games::alquerque

#endif // GAMES_ALQUERQUE_HPP
