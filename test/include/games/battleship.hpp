//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_BATTLESHIP_HPP
#define GAMES_BATTLESHIP_HPP

#include <ludi/geom/board.hpp>         // board
#include <ludi/geom/labels/labels.hpp> // labels
#include <ludi/geom/origin.hpp>        // origin
#include <ludi/geom/played.hpp>        // played
#include <ludi/geom/rect.hpp>          // rect
#include <ludi/geom/region.hpp>        // region

namespace games::battleship {

using ludi::rect;

// Battleship plays every square and counts and names them by row from the top and column from the left.
struct board
{
        ludi::region region;
        ludi::played played = ludi::played::all;
        ludi::origin origin = ludi::origin::top_left;
        ludi::labels labels = ludi::labels::battleship;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(ludi::board<board>);

inline constexpr auto standard = board{rect(10, 10)};

} // namespace games::battleship

#endif // GAMES_BATTLESHIP_HPP
