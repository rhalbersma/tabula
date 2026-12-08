//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_SQUARE_HPP
#define TABULA_SQUARE_HPP

#include <tabula/vector.hpp> // vector

namespace tabula {

// A square on the canonical grid: files left to right and ranks bottom to top, from 0 at a1.
struct square
{
        int file = 0;
        int rank = 0;

        [[nodiscard]] friend auto operator==(square const&, square const&) -> bool = default;
};

[[nodiscard]] constexpr auto operator+(square sq, vector v) noexcept
        -> square
{
        return {.file = sq.file + v.file, .rank = sq.rank + v.rank};
}

[[nodiscard]] constexpr auto operator-(square sq, vector v) noexcept
        -> square
{
        return {.file = sq.file - v.file, .rank = sq.rank - v.rank};
}

[[nodiscard]] constexpr auto operator-(square lhs, square rhs) noexcept
        -> vector
{
        return {.file = lhs.file - rhs.file, .rank = lhs.rank - rhs.rank};
}

} // namespace tabula

#endif // TABULA_SQUARE_HPP
