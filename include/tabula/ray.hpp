//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_RAY_HPP
#define TABULA_RAY_HPP

#include <tabula/detail/ray_bits.hpp> // ray_table
#include <tabula/embedding.hpp>       // embedding
#include <array>                      // array
#include <cstddef>                    // size_t
#include <ranges>                     // iota
#include <span>                       // span

namespace tabula {

// Indexed by compass direction, then by the bit of the square a slider starts from; built on first use.
template<embedding E>
inline constexpr auto rays = [] {
        constexpr auto const& storage = detail::ray_table<E>;
        auto table                    = std::array<std::array<std::span<std::size_t const>, storage[0].size()>, storage.size()>{};
        for (auto const d : std::views::iota(0UZ, table.size())) {
                for (auto const bit : std::views::iota(0UZ, table[d].size())) {
                        auto const& ray = storage[d][bit];
                        table[d][bit]   = std::span<std::size_t const>(ray.bits.data(), ray.length);
                }
        }
        return table;
}();

} // namespace tabula

#endif // TABULA_RAY_HPP
