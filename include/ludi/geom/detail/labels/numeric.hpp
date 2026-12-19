//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_LABELS_NUMERIC_HPP
#define LUDI_GEOM_DETAIL_LABELS_NUMERIC_HPP

#include <ludi/geom/detail/board.hpp>    // board, contains
#include <ludi/geom/detail/dihedral.hpp> // apply, inverse
#include <ludi/geom/detail/grid.hpp>     // apply, grid
#include <ludi/geom/detail/origin.hpp>   // to_dihedral
#include <ludi/geom/detail/square.hpp>   // square
#include <cstddef>                       // size_t
#include <stdexcept>                     // invalid_argument, out_of_range

namespace ludi {

// The square a number names, counted from 1 at the board's origin over its bounding rect, lakes included.
template<board B>
[[nodiscard]] constexpr auto from_numeric(B const& b, std::size_t number)
        -> square
{
        auto const d       = to_dihedral(b.origin);
        auto const counted = apply(d, detail::grid{.rect = b.region.bounding_rect(), .played = b.played});
        if (number < 1 or counted.size() < number) {
                throw std::out_of_range("a board numbers its played squares from 1");
        }
        auto const sq = apply(inverse(d), counted.rect, counted[number - 1]);
        if (not contains(b, sq)) {
                throw std::out_of_range("a number names a square the board plays on, not a lake");
        }
        return sq;
}

// The square's number, counted from 1 at the board's origin over its bounding rect, lakes included.
template<board B>
[[nodiscard]] constexpr auto to_numeric(B const& b, square sq)
        -> std::size_t
{
        if (not contains(b, sq)) {
                throw std::invalid_argument("a board numbers only the squares it plays on");
        }
        auto const d      = to_dihedral(b.origin);
        auto const bounds = b.region.bounding_rect();
        return apply(d, detail::grid{.rect = bounds, .played = b.played}).index(apply(d, bounds, sq)) + 1;
}

} // namespace ludi

#endif // LUDI_GEOM_DETAIL_LABELS_NUMERIC_HPP
