//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <tabula/bitboard.hpp>      // squares
#include <tabula/embedding.hpp>     // embedding
#include <tabula/labels/labels.hpp> // labels
#include <tabula/origin.hpp>        // origin
#include <tabula/padded.hpp>        // padded
#include <tabula/played.hpp>        // played
#include <tabula/rect.hpp>          // rect
#include <tabula/region.hpp>        // region

struct draughts
{
        tabula::region region;
        tabula::played played = tabula::played::even;
        tabula::origin origin = tabula::origin::top_left;
        tabula::labels labels = tabula::labels::numeric;
};

auto main() -> int
{
        constexpr auto international = tabula::embedding(draughts{tabula::rect(10, 10)}, tabula::padded{.right = 1});
        static_assert(tabula::squares<international>().size() == 50);
        return tabula::squares<international>().size() == 50 ? 0 : 1;
}
