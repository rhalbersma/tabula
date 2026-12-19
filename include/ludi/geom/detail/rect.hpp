//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_RECT_HPP
#define LUDI_GEOM_DETAIL_RECT_HPP

#include <ludi/geom/detail/labels/algebraic.hpp> // from_algebraic
#include <ludi/geom/detail/square.hpp>           // operator+, operator-, square
#include <ludi/geom/detail/vector.hpp>           // vector
#include <algorithm>                             // max, min
#include <cstddef>                               // size_t
#include <stdexcept>                             // invalid_argument
#include <string_view>                           // string_view

namespace ludi {

// The squares from an offset across an extent, rank by rank: a half-open block, empty by default.
struct rect
{
        square offset = {};
        vector extent = {};

        rect() = default;

        // The block from an offset across a nonnegative extent.
        constexpr rect(square first, vector size)
                : offset(first)
                , extent(size)
        {
                if (extent.file < 0 or extent.rank < 0) {
                        throw std::invalid_argument("a block's extent is nonnegative");
                }
        }

        // The width comes first: rect(10, 8) is ten files by eight ranks, from a1.
        constexpr rect(int width, int height)
                : rect(square{}, vector{.file = width, .rank = height})
        {}

        // One square.
        constexpr explicit rect(square s)
                : rect(s, vector{.file = 1, .rank = 1})
        {}

        // The block between two corners, both included, as notation names them.
        // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): bottom left before top right, as notation writes them
        constexpr rect(square first, square last)
                : rect(first, last - first + vector{.file = 1, .rank = 1})
        {}

        // One square by its algebraic name, so that rect(10, 10) - "j10" cuts it.
        template<std::size_t N>
        // NOLINTNEXTLINE(modernize-avoid-c-arrays, google-explicit-constructor, hicpp-explicit-conversions, misc-explicit-constructor): a name is one square
        constexpr rect(char const (&name)[N])
                : rect(from_algebraic(std::string_view(name, N - 1)))
        {}

        // A block by the algebraic names of its corners, such as rect("c5", "d6").
        template<std::size_t N, std::size_t M>
        // NOLINTNEXTLINE(modernize-avoid-c-arrays): the corners' names, bottom left first
        constexpr rect(char const (&first)[N], char const (&last)[M])
                : rect(from_algebraic(std::string_view(first, N - 1)), from_algebraic(std::string_view(last, M - 1)))
        {}

        [[nodiscard]] friend auto operator==(rect const&, rect const&) -> bool = default;

        [[nodiscard]] constexpr auto width() const noexcept
                -> int
        {
                return extent.file;
        }

        [[nodiscard]] constexpr auto height() const noexcept
                -> int
        {
                return extent.rank;
        }

        [[nodiscard]] constexpr auto empty() const noexcept
                -> bool
        {
                return width() == 0 or height() == 0;
        }

        [[nodiscard]] constexpr auto size() const noexcept
                -> std::size_t
        {
                return static_cast<std::size_t>(width()) * static_cast<std::size_t>(height());
        }

        // A step left of or below the offset wraps past the extent as unsigned.
        [[nodiscard]] constexpr auto contains(square s) const noexcept
                -> bool
        {
                auto const v = s - offset;
                return static_cast<unsigned>(v.file) < static_cast<unsigned>(width()) and static_cast<unsigned>(v.rank) < static_cast<unsigned>(height());
        }

        // The square's place among the rect's squares, rank by rank from the offset.
        [[nodiscard]] constexpr auto index(square s) const noexcept
                -> std::size_t
        {
                auto const v = s - offset;
                return static_cast<std::size_t>(v.file) + (static_cast<std::size_t>(v.rank) * static_cast<std::size_t>(width()));
        }

        [[nodiscard]] constexpr auto operator[](std::size_t n) const noexcept
                -> square
        {
                auto const w = static_cast<std::size_t>(width());
                return offset + vector{.file = static_cast<int>(n % w), .rank = static_cast<int>(n / w)};
        }

        // The smallest rect holding both, as Qt's QRect::united: an empty one adds nothing.
        [[nodiscard]] constexpr auto united(rect other) const
                -> rect
        {
                if (this->empty()) {
                        return other;
                }
                if (other.empty()) {
                        return *this;
                }
                auto const this_end  = this->offset + this->extent;
                auto const other_end = other.offset + other.extent;
                auto const first     = square{.file = std::min(this->offset.file, other.offset.file), .rank = std::min(this->offset.rank, other.offset.rank)};
                auto const end       = square{.file = std::max(this_end.file, other_end.file), .rank = std::max(this_end.rank, other_end.rank)};
                return {first, end - first};
        }
};

} // namespace ludi

#endif // LUDI_GEOM_DETAIL_RECT_HPP
