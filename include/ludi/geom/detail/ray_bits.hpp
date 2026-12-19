//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_RAY_BITS_HPP
#define LUDI_GEOM_DETAIL_RAY_BITS_HPP

#include <ludi/geom/detail/embedding.hpp> // embedding
#include <algorithm>                      // max
#include <array>                          // array
#include <cstddef>                        // size_t
#include <ranges>                         // iota
#include <span>                           // span

namespace ludi::detail {

// The bits a slider passes in one direction, nearest first, up to the first square the embedding lacks.
template<std::size_t Capacity>
struct ray_bits
{
        std::array<std::size_t, Capacity> bits{};
        std::size_t length = 0;
};

template<embedding E>
[[nodiscard]] constexpr auto make_ray_bits() noexcept
{
        // No step moves less than one file or rank, so no ray outruns the board's longer side.
        constexpr auto capacity   = static_cast<std::size_t>(std::max(E.region.bounding_rect().width(), E.region.bounding_rect().height()) - 1);
        constexpr auto directions = E.directions();
        auto table                = std::array<std::array<ray_bits<capacity>, E.size()>, directions.size()>{};
        constexpr auto bounds     = E.region.bounding_rect();
        for (auto const n : std::views::iota(0UZ, bounds.size())) {
                auto const from = bounds[n];
                if (not E.contains(from)) {
                        continue;
                }
                for (auto const d : std::views::iota(0UZ, directions.size())) {
                        auto& ray = table[d][E[from]];
                        for (auto to = from + directions[d]; E.contains(to); to = to + directions[d]) {
                                ray.bits[ray.length++] = E[to];
                        }
                }
        }
        return table;
}

// The storage the rays view, indexed as they are; built on first use.
template<embedding E>
inline constexpr auto ray_table = make_ray_bits<E>();

// Each ray of the table as a span over its bits, indexed as the table is.
template<embedding E>
using ray_spans = std::array<std::array<std::span<std::size_t const>, ray_table<E>[0].size()>, ray_table<E>.size()>;

} // namespace ludi::detail

#endif // LUDI_GEOM_DETAIL_RAY_BITS_HPP
