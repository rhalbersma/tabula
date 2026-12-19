//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/geom/bit_board.hpp>     // squares
#include <ludi/geom/embedding.hpp>     // embedding
#include <ludi/geom/labels/labels.hpp> // labels
#include <ludi/geom/origin.hpp>        // origin
#include <ludi/geom/padded.hpp>        // padded
#include <ludi/geom/played.hpp>        // played
#include <ludi/geom/rect.hpp>          // rect
#include <ludi/geom/region.hpp>        // region

struct draughts
{
        ludi::region region;
        ludi::played played = ludi::played::even;
        ludi::origin origin = ludi::origin::top_left;
        ludi::labels labels = ludi::labels::numeric;
};

auto main() -> int
{
        constexpr auto international = ludi::embedding(draughts{ludi::rect(10, 10)}, ludi::padded{.right = 1});
        static_assert(ludi::squares<international>().size() == 50);
        return ludi::squares<international>().size() == 50 ? 0 : 1;
}
