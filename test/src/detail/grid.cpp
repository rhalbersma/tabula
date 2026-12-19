//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <ludi/geom/detail/grid.hpp> // apply, grid
#include <ludi/geom/dihedral.hpp>    // dihedral
#include <ludi/geom/played.hpp>      // played
#include <ludi/geom/rect.hpp>        // rect
#include <ludi/geom/square.hpp>      // square
#include <boost/test/unit_test.hpp>  // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK
#include <algorithm>                 // all_of
#include <cstddef>                   // size_t
#include <ranges>                    // iota

using namespace ludi;

BOOST_AUTO_TEST_SUITE(Grid)

// Every grid from 1 by 1 to 7 by 7, of each colour.
constexpr auto every_grid(auto pred)
{
        for (auto const width : std::views::iota(1, 8)) {
                for (auto const height : std::views::iota(1, 8)) {
                        for (auto const p : {played::all, played::even, played::odd}) {
                                if (not pred(detail::grid{.rect = rect(width, height), .played = p})) {
                                        return false;
                                }
                        }
                }
        }
        return true;
}

// Whether index and subscript invert each other over the squares the grid plays.
constexpr auto inverts(detail::grid g)
        -> bool
{
        auto count = 0UZ;
        for (auto const n : std::views::iota(0UZ, g.rect.size())) {
                if (auto const sq = g.rect[n]; g.contains(sq)) {
                        if (g.index(sq) != count or g[count] != sq) {
                                return false;
                        }
                        ++count;
                }
        }
        return count == g.size();
}

BOOST_AUTO_TEST_CASE(IndexAndSubscriptInvertEachOther)
{
        static_assert(every_grid(inverts));
        BOOST_CHECK(every_grid(inverts));
}

// Whether the grid plays no square just past its rect's right or bottom edge.
constexpr auto stays_inside(detail::grid g)
        -> bool
{
        return not g.contains(square{.file = g.rect.width(), .rank = 0}) and not g.contains(square{.file = 0, .rank = -1});
}

BOOST_AUTO_TEST_CASE(AGridPlaysNoSquareOutsideItsRect)
{
        static_assert(every_grid(stays_inside));
        BOOST_CHECK(every_grid(stays_inside));
}

// Whether each grid's image under d plays the images of the squares the grid plays.
constexpr auto plays_the_images(dihedral d)
{
        return every_grid([d](detail::grid g) -> bool {
                auto const image = apply(d, g);
                return std::ranges::all_of(std::views::iota(0UZ, g.rect.size()), [&](std::size_t n) -> bool {
                        auto const sq = g.rect[n];
                        return g.contains(sq) == image.contains(apply(d, g.rect, sq));
                });
        });
}

BOOST_AUTO_TEST_CASE(TheColourPlayedFollowsTheBottomLeftSquare)
{
        static_assert(plays_the_images(dihedral::identity) and plays_the_images(dihedral::rotate90));
        static_assert(plays_the_images(dihedral::rotate180) and plays_the_images(dihedral::rotate270));
        static_assert(plays_the_images(dihedral::mirror_diagonal) and plays_the_images(dihedral::mirror_vertical));
        static_assert(plays_the_images(dihedral::mirror_antidiagonal) and plays_the_images(dihedral::mirror_horizontal));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
