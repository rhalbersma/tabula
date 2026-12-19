//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_INDEX_HPP
#define LUDI_GEOM_DETAIL_INDEX_HPP

#include <ludi/geom/detail/embedding.hpp> // embedding
#include <ludi/geom/detail/square.hpp>    // square
#include <compare>                        // strong_ordering
#include <cstddef>                        // size_t

namespace ludi {

// A place of one embedding's padded grid, so that an index of one board keys no table of another.
template<embedding E>
class index
{
        std::size_t m_value = 0;

public:
        index() = default;

        // The index of the place numbered i, which is less than E.size().
        constexpr explicit index(std::size_t i) noexcept
                : m_value(i)
        {}

        // The index of a place of E's padded grid of the colour played.
        constexpr explicit index(square sq) noexcept
                : m_value(E[sq])
        {}

        [[nodiscard]] friend auto operator==(index, index) -> bool                  = default;
        [[nodiscard]] friend auto operator<=>(index, index) -> std::strong_ordering = default;

        [[nodiscard]] constexpr explicit operator std::size_t() const noexcept
        {
                return m_value;
        }

        // The place in the board's frame: off the board for padding, the cut square for a hole.
        [[nodiscard]] constexpr explicit operator square() const noexcept
        {
                return E[m_value];
        }
};

} // namespace ludi

#endif // LUDI_GEOM_DETAIL_INDEX_HPP
