//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_OTHELLO_HPP
#define GAMES_OTHELLO_HPP

#include <tabula/board.hpp>         // board
#include <tabula/labels/labels.hpp> // labels
#include <tabula/origin.hpp>        // origin
#include <tabula/played.hpp>        // played
#include <tabula/rect.hpp>          // rect
#include <tabula/region.hpp>        // region

namespace games::othello {

using tabula::rect;

// Othello plays every square and counts and names them by column from the left and row from the top.
struct board
{
        tabula::region region;
        tabula::played played = tabula::played::all;
        tabula::origin origin = tabula::origin::top_left;
        tabula::labels labels = tabula::labels::othello;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(tabula::board<board>);

inline constexpr auto standard = board{rect(8, 8)};

} // namespace games::othello

#endif // GAMES_OTHELLO_HPP
