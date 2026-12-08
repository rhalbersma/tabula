//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_RECT_HPP
#define TABULA_RECT_HPP

#include <tabula/algebraic.hpp> // from_algebraic
#include <tabula/square.hpp>    // square
#include <algorithm>            // max, min
#include <cstddef>              // size_t
#include <string_view>          // string_view

namespace tabula {

// The squares between two corners, both included, as Qt's QRect holds them; empty by default.
struct rect
{
        square bottom_left = {.file = 0, .rank = 0};
        square top_right   = {.file = -1, .rank = -1};

        rect() = default;

        // The width comes first: rect(10, 8) is ten files by eight ranks, from a1.
        constexpr rect(int width, int height) noexcept
                : top_right{.file = width - 1, .rank = height - 1}
        {}

        // One square.
        constexpr explicit rect(square sq) noexcept
                : bottom_left(sq)
                , top_right(sq)
        {}

        // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): bottom left before top right, as the members are
        constexpr rect(square first, square last) noexcept
                : bottom_left(first)
                , top_right(last)
        {}

        // One square by its algebraic name, so that rect(10, 10) - "j10" cuts it.
        template<std::size_t N>
        // NOLINTNEXTLINE(modernize-avoid-c-arrays, google-explicit-constructor, hicpp-explicit-conversions): a name is one square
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
                return top_right.file - bottom_left.file + 1;
        }

        [[nodiscard]] constexpr auto height() const noexcept
                -> int
        {
                return top_right.rank - bottom_left.rank + 1;
        }

        [[nodiscard]] constexpr auto empty() const noexcept
                -> bool
        {
                return width() <= 0 or height() <= 0;
        }

        [[nodiscard]] constexpr auto size() const noexcept
                -> std::size_t
        {
                return empty() ? 0UZ : static_cast<std::size_t>(width()) * static_cast<std::size_t>(height());
        }

        [[nodiscard]] constexpr auto contains(square sq) const noexcept
                -> bool
        {
                return bottom_left.file <= sq.file and sq.file <= top_right.file and bottom_left.rank <= sq.rank and sq.rank <= top_right.rank;
        }

        // The square's place among the rect's squares, rank by rank from the bottom left.
        [[nodiscard]] constexpr auto index(square sq) const noexcept
                -> std::size_t
        {
                return static_cast<std::size_t>(sq.file - bottom_left.file + ((sq.rank - bottom_left.rank) * width()));
        }

        [[nodiscard]] constexpr auto operator[](std::size_t n) const noexcept
                -> square
        {
                auto const w = static_cast<std::size_t>(width());
                return {.file = bottom_left.file + static_cast<int>(n % w), .rank = bottom_left.rank + static_cast<int>(n / w)};
        }

        // The smallest rect holding both, as Qt's QRect::united: an empty one adds nothing.
        [[nodiscard]] constexpr auto united(rect other) const noexcept
                -> rect
        {
                if (this->empty()) {
                        return other;
                }
                if (other.empty()) {
                        return *this;
                }
                return rect(
                        square{.file = std::min(this->bottom_left.file, other.bottom_left.file), .rank = std::min(this->bottom_left.rank, other.bottom_left.rank)},
                        square{.file = std::max(this->top_right.file, other.top_right.file), .rank = std::max(this->top_right.rank, other.top_right.rank)}
                );
        }
};

} // namespace tabula

#endif // TABULA_RECT_HPP
