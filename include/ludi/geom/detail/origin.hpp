//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_ORIGIN_HPP
#define LUDI_GEOM_DETAIL_ORIGIN_HPP

#include <ludi/geom/detail/dihedral.hpp> // dihedral
#include <array>                         // array
#include <cstdint>                       // uint8_t
#include <utility>                       // to_underlying

namespace ludi {

// The corner a board's numbers count from, rank by rank and file by file away from it.
enum class origin : std::uint8_t
{
        bottom_left,
        bottom_right,
        top_left,
        top_right,
};

// The symmetry that brings the origin to the bottom left, which is its own inverse.
[[nodiscard]] constexpr auto to_dihedral(origin o) noexcept
        -> dihedral
{
        return std::array{dihedral::identity, dihedral::mirror_horizontal, dihedral::mirror_vertical, dihedral::rotate180}[std::to_underlying(o)];
}

} // namespace ludi

#endif // LUDI_GEOM_DETAIL_ORIGIN_HPP
