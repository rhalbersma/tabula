//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_GRID_HPP
#define LUDI_GEOM_DETAIL_GRID_HPP

#include <ludi/geom/detail/dihedral.hpp> // apply, dihedral
#include <ludi/geom/detail/played.hpp>   // played
#include <ludi/geom/detail/rect.hpp>     // rect
#include <ludi/geom/detail/square.hpp>   // square
#include <cstddef>                       // size_t
#include <utility>                       // to_underlying

namespace ludi::detail {

// The squares a board plays on within its bounding rect: all of them, or one colour of its chequer.
struct grid
{
        ludi::rect rect;
        ludi::played played = ludi::played::all;

        [[nodiscard]] friend auto operator==(grid const&, grid const&) -> bool = default;

        [[nodiscard]] constexpr auto plays(square sq) const noexcept
                -> bool
        {
                return played == ludi::played::all or (sq.file + sq.rank) % 2 == std::to_underlying(played);
        }

        [[nodiscard]] constexpr auto contains(square sq) const noexcept
                -> bool
        {
                return rect.contains(sq) and plays(sq);
        }

        [[nodiscard]] constexpr auto size() const noexcept
                -> std::size_t
        {
                return played == ludi::played::all ? rect.size() : (rect.size() + (plays(rect.offset) ? 1UZ : 0UZ)) / 2;
        }

        // The played squares before this one, rank by rank from the bottom left.
        [[nodiscard]] constexpr auto index(square sq) const noexcept
                -> std::size_t
        {
                return played == ludi::played::all ? rect.index(sq) : rect.index(sq) / 2;
        }

        // The played square with n played squares before it.
        [[nodiscard]] constexpr auto operator[](std::size_t n) const noexcept
                -> square
        {
                if (played == ludi::played::all) {
                        return rect[n];
                }
                // On an odd width every played place has the offset's parity; on an even width, each rank's.
                auto const width = static_cast<std::size_t>(rect.width());
                auto const first = plays(rect.offset) ? 0UZ : 1UZ;
                auto const place = 2 * n;
                return rect[place + (width % 2 != 0 ? first : (first + (place / width)) % 2)];
        }
};

// The image of a grid, whose played colour follows the bottom left square to wherever it lands.
[[nodiscard]] constexpr auto apply(dihedral d, grid g) noexcept
        -> grid
{
        auto const image = apply(d, g.rect);
        if (g.played == played::all) {
                return {.rect = image, .played = played::all};
        }
        auto const corner      = apply(d, g.rect, g.rect.offset);
        auto const even_corner = (corner.file + corner.rank) % 2 == 0;
        return {.rect = image, .played = g.plays(g.rect.offset) == even_corner ? played::even : played::odd};
}

} // namespace ludi::detail

#endif // LUDI_GEOM_DETAIL_GRID_HPP
