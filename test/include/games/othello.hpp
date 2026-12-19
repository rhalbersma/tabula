//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_OTHELLO_HPP
#define GAMES_OTHELLO_HPP

#include <ludi/geom/board.hpp>         // board
#include <ludi/geom/labels/labels.hpp> // labels
#include <ludi/geom/origin.hpp>        // origin
#include <ludi/geom/played.hpp>        // played
#include <ludi/geom/rect.hpp>          // rect
#include <ludi/geom/region.hpp>        // region

namespace games::othello {

using ludi::rect;

// Othello plays every square and counts and names them by column from the left and row from the top.
struct board
{
        ludi::region region;
        ludi::played played = ludi::played::all;
        ludi::origin origin = ludi::origin::top_left;
        ludi::labels labels = ludi::labels::othello;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(ludi::board<board>);

inline constexpr auto standard = board{rect(8, 8)};

} // namespace games::othello

#endif // GAMES_OTHELLO_HPP
