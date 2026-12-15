//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_JANGGI_HPP
#define GAMES_JANGGI_HPP

#include <tabula/board.hpp>         // board
#include <tabula/embedding.hpp>     // embedding
#include <tabula/labels/labels.hpp> // labels
#include <tabula/origin.hpp>        // origin
#include <tabula/padded.hpp>        // padded
#include <tabula/played.hpp>        // played
#include <tabula/rect.hpp>          // rect
#include <tabula/region.hpp>        // region

namespace games::janggi {

using tabula::rect;

// Janggi plays on the points of nine files and ten ranks and names them from a1; it has no river.
struct board
{
        tabula::region region;
        tabula::played played = tabula::played::all;
        tabula::origin origin = tabula::origin::bottom_left;
        tabula::labels labels = tabula::labels::algebraic;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(tabula::board<board>);

inline constexpr auto standard = board{rect(9, 10)};

// The nine points each side's general stays within.
inline constexpr auto palace_cho = rect("d1", "f3");
inline constexpr auto palace_han = rect("d8", "f10");

// The board embedded, named by width and height: one padding file keeps an east or west step from wrapping.
inline constexpr auto embedded_10x10 = tabula::embedding(standard, tabula::padded{.right = 1});

static_assert(embedded_10x10.width() == 10 and embedded_10x10.height() == 10);

} // namespace games::janggi

#endif // GAMES_JANGGI_HPP
