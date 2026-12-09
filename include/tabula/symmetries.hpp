//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_SYMMETRIES_HPP
#define TABULA_SYMMETRIES_HPP

#include <tabula/board.hpp>       // board
#include <tabula/detail/grid.hpp> // apply, grid
#include <tabula/dihedral.hpp>    // apply, dihedral, dihedral_elements
#include <tabula/region.hpp>      // apply
#include <array>                  // array
#include <cstddef>                // size_t
#include <ranges>                 // iota

namespace tabula {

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

} // namespace tabula

#endif // TABULA_SYMMETRIES_HPP
