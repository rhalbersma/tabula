//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_LABELS_BATTLESHIP_HPP
#define LUDI_GEOM_DETAIL_LABELS_BATTLESHIP_HPP

#include <ludi/geom/detail/board.hpp>   // board
#include <ludi/geom/detail/decimal.hpp> // from_decimal, to_decimal
#include <ludi/geom/detail/square.hpp>  // square
#include <stdexcept>                    // invalid_argument
#include <string>                       // string
#include <string_view>                  // string_view

namespace ludi {

// The square's Battleship name, such as B7: its row lettered from the top and its column numbered from the left.
template<board B>
[[nodiscard]] constexpr auto to_battleship(B const& b, square sq)
        -> std::string
{
        auto const bounds = b.region.bounding_rect();
        auto const top    = bounds.offset.rank + bounds.height() - 1;
        return static_cast<char>('A' + (top - sq.rank)) + detail::to_decimal(sq.file - bounds.offset.file + 1);
}

// The square a Battleship name such as B7 gives on the board.
template<board B>
[[nodiscard]] constexpr auto from_battleship(B const& b, std::string_view name)
        -> square
{
        if (name.empty() or name.front() < 'A' or 'Z' < name.front()) {
                throw std::invalid_argument("a Battleship name starts with a row letter from A to Z");
        }
        auto const bounds = b.region.bounding_rect();
        auto const top    = bounds.offset.rank + bounds.height() - 1;
        return {.file = bounds.offset.file + detail::from_decimal(name.substr(1)) - 1, .rank = top - (name.front() - 'A')};
}

} // namespace ludi

#endif // LUDI_GEOM_DETAIL_LABELS_BATTLESHIP_HPP
