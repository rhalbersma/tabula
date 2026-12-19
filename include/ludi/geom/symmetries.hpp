//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_SYMMETRIES_HPP
#define LUDI_GEOM_SYMMETRIES_HPP

#include <ludi/geom/detail/board.hpp>    // board
#include <ludi/geom/detail/dihedral.hpp> // apply, dihedral, dihedral_elements
#include <ludi/geom/detail/grid.hpp>     // apply, grid
#include <array>                         // array
#include <ranges>                        // iota

namespace ludi {

// Which of the eight symmetries map the board onto itself, its squares and the colour it plays, indexed by dihedral.
template<board B>
[[nodiscard]] constexpr auto symmetries(B const& b) noexcept
        -> std::array<bool, dihedral_elements>
{
        auto const grid = detail::grid{.rect = b.region.bounding_rect(), .played = b.played};
        auto result     = std::array<bool, dihedral_elements>{};
        for (auto const n : std::views::iota(0UZ, result.size())) {
                auto const d = static_cast<dihedral>(n);
                result[n]    = apply(d, b.region) == b.region and apply(d, grid) == grid;
        }
        return result;
}

} // namespace ludi

#endif // LUDI_GEOM_SYMMETRIES_HPP
