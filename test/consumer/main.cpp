//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/geom/board.hpp>         // board, size
#include <ludi/geom/embedding.hpp>     // embedding
#include <ludi/geom/labels/labels.hpp> // labels
#include <ludi/geom/origin.hpp>        // origin
#include <ludi/geom/played.hpp>        // played
#include <ludi/geom/rect.hpp>          // rect
#include <ludi/geom/region.hpp>        // region

struct chess
{
        ludi::region region;
        ludi::played played = ludi::played::all;
        ludi::origin origin = ludi::origin::bottom_left;
        ludi::labels labels = ludi::labels::algebraic;
};

auto main() -> int
{
        constexpr auto standard = chess{ludi::rect(8, 8)};
        static_assert(ludi::board<chess>);
        static_assert(ludi::size(standard) == 64);
        static_assert(ludi::embedding(standard).size() == 64);
        return ludi::size(standard) == 64 ? 0 : 1;
}
