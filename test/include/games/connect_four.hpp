//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_CONNECT_FOUR_HPP
#define GAMES_CONNECT_FOUR_HPP

#include <ludi/geom/board.hpp>         // board
#include <ludi/geom/dihedral.hpp>      // dihedral
#include <ludi/geom/embedding.hpp>     // embedding
#include <ludi/geom/labels/labels.hpp> // labels
#include <ludi/geom/origin.hpp>        // origin
#include <ludi/geom/padded.hpp>        // padded
#include <ludi/geom/played.hpp>        // played
#include <ludi/geom/rect.hpp>          // rect
#include <ludi/geom/region.hpp>        // region

namespace games::connect_four {

using ludi::rect;

// Connect Four plays every square and counts and names them algebraically, as its discs stack from the bottom.
struct board
{
        ludi::region region;
        ludi::played played = ludi::played::all;
        ludi::origin origin = ludi::origin::bottom_left;
        ludi::labels labels = ludi::labels::algebraic;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(ludi::board<board>);

inline constexpr auto standard = board{rect(7, 6)};

// John Tromp's Fhourstones bitboard: column by column from a1, a sentinel above each, so a drop adds one to its column.
inline constexpr auto embedded_7x7 = ludi::embedding(standard.region, standard.played, ludi::padded{.right = 1}, ludi::dihedral::mirror_diagonal);

static_assert(embedded_7x7.width() == 7 and embedded_7x7.height() == 7 and embedded_7x7.size() == 49);

} // namespace games::connect_four

#endif // GAMES_CONNECT_FOUR_HPP
