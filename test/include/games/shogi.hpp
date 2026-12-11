//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_SHOGI_HPP
#define GAMES_SHOGI_HPP

#include <tabula/board.hpp>         // board
#include <tabula/labels/labels.hpp> // labels
#include <tabula/origin.hpp>        // origin
#include <tabula/played.hpp>        // played
#include <tabula/rect.hpp>          // rect
#include <tabula/region.hpp>        // region

namespace games::shogi {

using tabula::rect;

// Shogi plays every square and counts and names its squares from the top right; engines differ in the padding.
struct board
{
        tabula::region region;
        tabula::played played = tabula::played::all;
        tabula::origin origin = tabula::origin::top_right;
        tabula::labels labels = tabula::labels::shogi;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(tabula::board<board>);

inline constexpr auto standard  = board{rect(9, 9)};
inline constexpr auto minishogi = board{rect(5, 5)};

} // namespace games::shogi

#endif // GAMES_SHOGI_HPP
