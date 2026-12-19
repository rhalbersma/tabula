//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_VECTOR_HPP
#define LUDI_GEOM_DETAIL_VECTOR_HPP

namespace ludi {

// A step between squares: files to the right and ranks upward.
struct vector
{
        int file = 0;
        int rank = 0;

        [[nodiscard]] friend auto operator==(vector const&, vector const&) -> bool = default;
};

[[nodiscard]] constexpr auto operator-(vector v) noexcept
        -> vector
{
        return {.file = -v.file, .rank = -v.rank};
}

[[nodiscard]] constexpr auto operator+(vector lhs, vector rhs) noexcept
        -> vector
{
        return {.file = lhs.file + rhs.file, .rank = lhs.rank + rhs.rank};
}

[[nodiscard]] constexpr auto operator-(vector lhs, vector rhs) noexcept
        -> vector
{
        return {.file = lhs.file - rhs.file, .rank = lhs.rank - rhs.rank};
}

[[nodiscard]] constexpr auto operator*(int n, vector v) noexcept
        -> vector
{
        return {.file = n * v.file, .rank = n * v.rank};
}

[[nodiscard]] constexpr auto operator*(vector v, int n) noexcept
        -> vector
{
        return n * v;
}

} // namespace ludi

#endif // LUDI_GEOM_DETAIL_VECTOR_HPP
