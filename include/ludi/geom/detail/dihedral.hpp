//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_DIHEDRAL_HPP
#define LUDI_GEOM_DETAIL_DIHEDRAL_HPP

#include <ludi/geom/detail/rect.hpp>   // rect
#include <ludi/geom/detail/square.hpp> // square
#include <ludi/geom/detail/vector.hpp> // vector
#include <algorithm>                   // min
#include <array>                       // array
#include <cstdint>                     // uint8_t
#include <utility>                     // to_underlying

namespace ludi {

// The eight symmetries of a square grid: the rotations anticlockwise, then the mirrors.
enum class dihedral : std::uint8_t
{
        identity,
        rotate90,
        rotate180,
        rotate270,
        mirror_diagonal,     // a1-h8 stays
        mirror_vertical,     // top and bottom swap
        mirror_antidiagonal, // a8-h1 stays
        mirror_horizontal,   // left and right swap
};

inline constexpr auto dihedral_elements = 8UZ;

[[nodiscard]] constexpr auto apply(dihedral d, vector v) noexcept
        -> vector
{
        // Each symmetry's matrix, row by row: the file then the rank it gives.
        static constexpr auto matrices = std::array<std::array<int, 4>, dihedral_elements>{
                {
                        {1, 0, 0, 1},   // identity
                        {0, -1, 1, 0},  // rotate90
                        {-1, 0, 0, -1}, // rotate180
                        {0, 1, -1, 0},  // rotate270
                        {0, 1, 1, 0},   // mirror_diagonal
                        {1, 0, 0, -1},  // mirror_vertical
                        {0, -1, -1, 0}, // mirror_antidiagonal
                        {-1, 0, 0, 1},  // mirror_horizontal
                },
        };
        auto const& [a, b, c, e] = matrices[std::to_underlying(d)];
        return {.file = (a * v.file) + (b * v.rank), .rank = (c * v.file) + (e * v.rank)};
}

// Whether the symmetry turns files into ranks, so that a width becomes a height.
[[nodiscard]] constexpr auto transposes(dihedral d) noexcept
        -> bool
{
        return apply(d, vector{.file = 1, .rank = 0}).file == 0;
}

// The symmetry that applies rhs first and lhs second.
[[nodiscard]] constexpr auto operator*(dihedral lhs, dihedral rhs) noexcept
        -> dihedral
{
        auto const east  = vector{.file = 1, .rank = 0};
        auto const north = vector{.file = 0, .rank = 1};
        auto const image = [=](dihedral g) -> bool {
                return apply(g, east) == apply(lhs, apply(rhs, east)) and apply(g, north) == apply(lhs, apply(rhs, north));
        };
        auto g = dihedral::identity;
        while (not image(g)) {
                g = static_cast<dihedral>(std::to_underlying(g) + 1);
        }
        return g;
}

[[nodiscard]] constexpr auto inverse(dihedral d) noexcept
        -> dihedral
{
        return d == dihedral::rotate90 ? dihedral::rotate270 : d == dihedral::rotate270 ? dihedral::rotate90
                                                                                        : d;
}

// The image of a rect, anchored at the same offset.
[[nodiscard]] constexpr auto apply(dihedral d, rect bounds) noexcept
        -> rect
{
        if (transposes(d)) {
                bounds.extent = {.file = bounds.extent.rank, .rank = bounds.extent.file};
        }
        return bounds;
}

// The image of a square of bounds, within the image of bounds.
[[nodiscard]] constexpr auto apply(dihedral d, rect bounds, square s) noexcept
        -> square
{
        auto const corner = apply(d, bounds.extent - vector{.file = 1, .rank = 1});
        auto const shift  = vector{.file = std::min(corner.file, 0), .rank = std::min(corner.rank, 0)};
        return bounds.offset + (apply(d, s - bounds.offset) - shift);
}

} // namespace ludi

#endif // LUDI_GEOM_DETAIL_DIHEDRAL_HPP
