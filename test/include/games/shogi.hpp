//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_SHOGI_HPP
#define GAMES_SHOGI_HPP

#include <ludi/geom/board.hpp>         // board
#include <ludi/geom/labels/labels.hpp> // labels
#include <ludi/geom/origin.hpp>        // origin
#include <ludi/geom/played.hpp>        // played
#include <ludi/geom/rect.hpp>          // rect
#include <ludi/geom/region.hpp>        // region

namespace games::shogi {

using ludi::rect;

// Shogi plays every square and counts and names its squares from the top right; engines differ in the padding.
struct board
{
        ludi::region region;
        ludi::played played = ludi::played::all;
        ludi::origin origin = ludi::origin::top_right;
        ludi::labels labels = ludi::labels::shogi;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(ludi::board<board>);

inline constexpr auto standard  = board{rect(9, 9)};
inline constexpr auto minishogi = board{rect(5, 5)};

} // namespace games::shogi

#endif // GAMES_SHOGI_HPP
