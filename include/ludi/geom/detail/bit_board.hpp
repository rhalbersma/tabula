//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_BIT_BOARD_HPP
#define LUDI_GEOM_DETAIL_BIT_BOARD_HPP

#include <ludi/geom/detail/compass.hpp>            // compass, compass_points
#include <ludi/geom/detail/embedding.hpp>          // embedding
#include <ludi/geom/detail/index.hpp>              // index
#include <ludi/geom/detail/ray.hpp>                // rays
#include <ludi/geom/detail/square.hpp>             // operator+, square
#include <xstd/bits/bit_set/bit_fixed_set.hpp>     // basic_bit_fixed_set
#include <xstd/bits/bit_type_traits/bit_align.hpp> // bit_align
#include <xstd/bits/bit_type_traits/bit_least.hpp> // bit_least
#include <algorithm>                               // any_of, min
#include <array>                                   // array
#include <cstddef>                                 // ptrdiff_t, size_t
#include <limits>                                  // numeric_limits
#include <ranges>                                  // iota, range_value_t

namespace ludi::detail {

// The lowest index of a square, which a bit_board's first bit stands for.
template<embedding E>
inline constexpr auto first_index = [] -> std::size_t {
        auto const bounds = E.region.bounding_rect();
        auto first        = std::numeric_limits<std::size_t>::max();
        for (auto const n : std::views::iota(0UZ, bounds.size())) {
                if (auto const sq = bounds[n]; E.contains(sq)) {
                        first = std::min(first, E[sq]);
                }
        }
        return first;
}();

// A bit_board's bits stand for the indices from the first square's on, so that every stride is the same in both.
template<embedding E>
struct bit_board_mapping
{
        [[nodiscard]] static constexpr auto to_index(index<E> i) noexcept
                -> std::size_t
        {
                return static_cast<std::size_t>(i) - first_index<E>;
        }

        [[nodiscard]] static constexpr auto from_index(std::size_t n) noexcept
                -> index<E>
        {
                return index<E>(n + first_index<E>);
        }
};

template<embedding E>
using bit_board = xstd::bit_align<xstd::bit_least<xstd::basic_bit_fixed_set<index<E>, std::size_t, E.valid_size(), bit_board_mapping<E>>>>;

// The embedding an index type belongs to.
template<class Index>
struct index_embedding;

template<embedding E>
struct index_embedding<index<E>>
{
        static constexpr auto value = E;
};

template<class B>
inline constexpr auto embedding_of = index_embedding<std::ranges::range_value_t<B>>::value;

// Iterated as bit_board<E>(square_set<E>): GCC with -fsanitize=null cannot prove a variable template's address non-null.
template<embedding E>
inline constexpr auto square_set = [] -> bit_board<E> {
        auto const bounds = E.region.bounding_rect();
        auto set          = bit_board<E>{};
        for (auto const n : std::views::iota(0UZ, bounds.size())) {
                if (auto const sq = bounds[n]; E.contains(sq)) {
                        set.insert(index<E>(sq));
                }
        }
        return set;
}();

// The squares whose N steps along D stay on the board.
template<embedding E, compass D, int N>
[[nodiscard]] constexpr auto make_stays()
        -> bit_board<E>
{
        auto set = bit_board<E>{};
        for (index<E> const i : bit_board<E>(square_set<E>)) {
                if (E.contains(static_cast<square>(i) + (N * E.direction(D)))) {
                        set.insert(i);
                }
        }
        return set;
}

template<embedding E, compass D, int N>
// NOLINTNEXTLINE(modernize-avoid-c-style-cast): no cast is written, the check misreads the compass argument
inline constexpr auto stays = make_stays<E, D, N>();

// Whether N strides along D carry a square onto another square than the one N steps reach, wrapping past an edge.
template<embedding E, compass D, int N>
[[nodiscard]] constexpr auto make_wraps() noexcept
        -> bool
{
        constexpr auto stride = static_cast<std::ptrdiff_t>(N) * E.stride(D);
        return std::ranges::any_of(bit_board<E>(square_set<E>), [](index<E> i) -> bool {
                auto const landing = static_cast<std::ptrdiff_t>(static_cast<std::size_t>(i)) + stride;
                return not stays<E, D, N>.contains(i) and landing >= 0 and E.contains(static_cast<std::size_t>(landing));
        });
}

template<embedding E, compass D, int N>
// NOLINTNEXTLINE(modernize-avoid-c-style-cast): no cast is written, the check misreads the compass argument
inline constexpr auto wraps = make_wraps<E, D, N>();

template<embedding E>
using ray_set_table = std::array<std::array<bit_board<E>, E.valid_size()>, compass_points>;

// The squares each ray passes, nearest first, by direction and then by bit.
template<embedding E>
inline constexpr auto ray_sets = [] -> ray_set_table<E> {
        auto table = ray_set_table<E>{};
        for (auto const d : std::views::iota(0UZ, compass_points)) {
                for (index<E> const i : bit_board<E>(square_set<E>)) {
                        auto& set = table[d][static_cast<std::size_t>(i) - first_index<E>];
                        for (auto const n : rays<E>[d][static_cast<std::size_t>(i)]) {
                                set.insert(index<E>(n));
                        }
                }
        }
        return table;
}();

} // namespace ludi::detail

#endif // LUDI_GEOM_DETAIL_BIT_BOARD_HPP
