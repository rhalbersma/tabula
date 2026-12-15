//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_CONNECT_FOUR_HPP
#define GAMES_CONNECT_FOUR_HPP

#include <tabula/board.hpp>         // board
#include <tabula/dihedral.hpp>      // dihedral
#include <tabula/embedding.hpp>     // embedding
#include <tabula/labels/labels.hpp> // labels
#include <tabula/origin.hpp>        // origin
#include <tabula/padded.hpp>        // padded
#include <tabula/played.hpp>        // played
#include <tabula/rect.hpp>          // rect
#include <tabula/region.hpp>        // region

namespace games::connect_four {

using tabula::rect;

// Connect Four plays every square and counts and names them algebraically, as its discs stack from the bottom.
struct board
{
        tabula::region region;
        tabula::played played = tabula::played::all;
        tabula::origin origin = tabula::origin::bottom_left;
        tabula::labels labels = tabula::labels::algebraic;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(tabula::board<board>);

inline constexpr auto standard = board{rect(7, 6)};

// John Tromp's Fhourstones bitboard: column by column from a1, a sentinel above each, so a drop adds one to its column.
inline constexpr auto embedded_7x7 = tabula::embedding(standard.region, standard.played, tabula::padded{.right = 1}, tabula::dihedral::mirror_diagonal);

static_assert(embedded_7x7.width() == 7 and embedded_7x7.height() == 7 and embedded_7x7.size() == 49);

} // namespace games::connect_four

#endif // GAMES_CONNECT_FOUR_HPP
