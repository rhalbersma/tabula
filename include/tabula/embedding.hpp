//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_EMBEDDING_HPP
#define TABULA_EMBEDDING_HPP

#include <tabula/board.hpp>       // board
#include <tabula/compass.hpp>     // compass, compass_points
#include <tabula/detail/grid.hpp> // apply, grid
#include <tabula/dihedral.hpp>    // apply, dihedral, inverse
#include <tabula/padded.hpp>      // padded
#include <tabula/played.hpp>      // played
#include <tabula/region.hpp>      // apply, region
#include <tabula/square.hpp>      // square
#include <tabula/vector.hpp>      // vector
#include <algorithm>              // max, min
#include <array>                  // array
#include <cstddef>                // ptrdiff_t, size_t
#include <limits>                 // numeric_limits
#include <ranges>                 // iota
#include <stdexcept>              // invalid_argument, out_of_range
#include <utility>                // to_underlying

namespace tabula {

// A board with padding, oriented to fit the fewest bits; boards with the same squares once oriented share it.
struct embedding
{
        tabula::region region;
        tabula::played played = tabula::played::all;
        tabula::padded padded = {};

        // A region already in the embedding's own orientation.
        constexpr embedding(tabula::region r, tabula::played p, tabula::padded pad)
                : region(r)
                , played(p)
                , padded(pad)
        {
                if (not has_uniform_strides(region.bounding_rect().width(), played, padded)) {
                        throw std::invalid_argument("a chequer's padded width is odd, so that every rank has the same strides");
                }
        }

        // Whether every rank steps by the same strides: on a chequer, only an odd padded width interleaves the ranks.
        [[nodiscard]] static constexpr auto has_uniform_strides(int width, tabula::played p, tabula::padded pad) noexcept
                -> bool
        {
                return p == tabula::played::all or (width + pad.left + pad.right) % 2 != 0;
        }

        // A board with padding, oriented to fit the fewest bits.
        template<board B>
        constexpr explicit embedding(B const& b, tabula::padded pad = {});

        [[nodiscard]] friend auto operator==(embedding const&, embedding const&) -> bool = default;

        [[nodiscard]] constexpr auto width() const noexcept
                -> int
        {
                return region.bounding_rect().width() + padded.left + padded.right;
        }

        [[nodiscard]] constexpr auto height() const noexcept
                -> int
        {
                return region.bounding_rect().height() + padded.top + padded.bottom;
        }

        [[nodiscard]] constexpr auto contains(square sq) const noexcept
                -> bool
        {
                return region.contains(sq) and detail::grid{.rect = region.bounding_rect(), .played = played}.plays(sq);
        }

        // The bit of a square in the embedding's orientation.
        [[nodiscard]] constexpr auto index(square sq) const noexcept
                -> std::size_t
        {
                return place(sq.file - region.bounding_rect().offset.file + padded.left, sq.rank - region.bounding_rect().offset.rank + padded.bottom);
        }

        // The square whose bit this is.
        [[nodiscard]] constexpr auto operator[](std::size_t bit) const
                -> square
        {
                auto const bounds = region.bounding_rect();
                for (auto const n : std::views::iota(0UZ, bounds.size())) {
                        if (auto const sq = bounds[n]; contains(sq) and index(sq) == bit) {
                                return sq;
                        }
                }
                throw std::out_of_range("no square of the embedding has that bit");
        }

        // The bits of the padded grid, sentinels included.
        [[nodiscard]] constexpr auto size() const noexcept
                -> std::size_t
        {
                return place(width() - 1, height() - 1) + 1;
        }

        // The span of bits from the lowest to the highest square's.
        [[nodiscard]] constexpr auto valid_size() const noexcept
                -> std::size_t
        {
                auto const bounds = region.bounding_rect();
                auto first        = std::numeric_limits<std::size_t>::max();
                auto last         = 0UZ;
                for (auto const n : std::views::iota(0UZ, bounds.size())) {
                        if (auto const sq = bounds[n]; contains(sq)) {
                                first = std::min(first, index(sq));
                                last  = std::max(last, index(sq));
                        }
                }
                return last - first + 1;
        }

        // The steps between neighbours, diagonal ones and two-square orthogonal ones on a chequer.
        [[nodiscard]] constexpr auto directions() const noexcept
                -> std::array<vector, compass_points>
        {
                auto const step = played == tabula::played::all ? 1 : 2;
                return {
                        {
                                {.file = 0, .rank = step},  // N
                                {.file = 1, .rank = 1},     // NE
                                {.file = step, .rank = 0},  // E
                                {.file = 1, .rank = -1},    // SE
                                {.file = 0, .rank = -step}, // S
                                {.file = -1, .rank = -1},   // SW
                                {.file = -step, .rank = 0}, // W
                                {.file = -1, .rank = 1},    // NW
                        },
                };
        }

        // How far each direction's step moves a square's bit.
        [[nodiscard]] constexpr auto strides() const noexcept
                -> std::array<std::ptrdiff_t, compass_points>
        {
                auto table = std::array<std::ptrdiff_t, compass_points>{};
                for (auto const d : std::views::iota(0UZ, table.size())) {
                        auto const step = directions()[d];
                        auto const span = step.file + (step.rank * width());
                        table[d]        = played == tabula::played::all ? span : span / 2;
                }
                return table;
        }

        [[nodiscard]] constexpr auto direction(compass c) const noexcept
                -> vector
        {
                return directions()[std::to_underlying(c)];
        }

        [[nodiscard]] constexpr auto stride(compass c) const noexcept
                -> std::ptrdiff_t
        {
                return strides()[std::to_underlying(c)];
        }

private:
        template<board B>
        constexpr embedding(B const& b, tabula::padded pad, dihedral d)
                : embedding(apply(d, b.region), apply(d, detail::grid{.rect = b.region.bounding_rect(), .played = b.played}).played, pad)
        {}

        // The bit at a place of the padded grid, which a chequer halves, its played places all of one parity.
        [[nodiscard]] constexpr auto place(int file, int rank) const noexcept
                -> std::size_t
        {
                auto const linear = static_cast<std::size_t>(file) + (static_cast<std::size_t>(rank) * static_cast<std::size_t>(width()));
                return played == tabula::played::all ? linear : linear / 2;
        }
};

// The symmetry from the board's squares to those of its embedding with this padding.
template<board B>
[[nodiscard]] constexpr auto orientation(B const& b, padded pad = {}) noexcept
        -> dihedral
{
        auto const bounds = b.region.bounding_rect();
        // An odd chequer on an even side mirrors onto an even one, so that both colours of a board share their bits.
        auto const normal = b.played != played::odd ? dihedral::identity : bounds.width() % 2 == 0 ? dihedral::mirror_horizontal
                                                                   : bounds.height() % 2 == 0      ? dihedral::mirror_vertical
                                                                                                   : dihedral::identity;
        // The four that keep ranks as rows come first, so that a tie never transposes the board.
        constexpr auto candidates = std::array{dihedral::identity, dihedral::rotate180, dihedral::mirror_vertical, dihedral::mirror_horizontal, dihedral::mirror_diagonal, dihedral::mirror_antidiagonal, dihedral::rotate90, dihedral::rotate270};
        auto best                 = normal;
        auto best_size            = std::numeric_limits<std::size_t>::max();
        for (auto const c : candidates) {
                auto const d    = c * normal;
                auto const grid = apply(d, detail::grid{.rect = bounds, .played = b.played});
                if (not embedding::has_uniform_strides(grid.rect.width(), grid.played, pad)) {
                        continue;
                }
                if (auto const size = embedding(apply(d, b.region), grid.played, pad).valid_size(); size < best_size) {
                        best      = d;
                        best_size = size;
                }
        }
        return best;
}

template<board B>
constexpr embedding::embedding(B const& b, tabula::padded pad)
        : embedding(b, pad, orientation(b, pad))
{}

// The bit of one of the board's squares in its embedding with this padding.
template<board B>
[[nodiscard]] constexpr auto to_embedded(B const& b, square sq, padded pad = {})
        -> std::size_t
{
        return embedding(b, pad).index(apply(orientation(b, pad), b.region.bounding_rect(), sq));
}

// The board's square whose bit this is in its embedding with this padding.
template<board B>
[[nodiscard]] constexpr auto from_embedded(B const& b, std::size_t bit, padded pad = {})
        -> square
{
        auto const d = orientation(b, pad);
        return apply(inverse(d), apply(d, b.region.bounding_rect()), embedding(b, pad)[bit]);
}

} // namespace tabula

#endif // TABULA_EMBEDDING_HPP
