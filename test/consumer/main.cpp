//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <tabula/board.hpp>         // board, size
#include <tabula/embedding.hpp>     // embedding
#include <tabula/labels/labels.hpp> // labels
#include <tabula/origin.hpp>        // origin
#include <tabula/played.hpp>        // played
#include <tabula/rect.hpp>          // rect
#include <tabula/region.hpp>        // region

struct chess
{
        tabula::region region;
        tabula::played played = tabula::played::all;
        tabula::origin origin = tabula::origin::bottom_left;
        tabula::labels labels = tabula::labels::algebraic;
};

auto main() -> int
{
        constexpr auto standard = chess{tabula::rect(8, 8)};
        static_assert(tabula::board<chess>);
        static_assert(tabula::size(standard) == 64);
        static_assert(tabula::embedding(standard).size() == 64);
        return tabula::size(standard) == 64 ? 0 : 1;
}
