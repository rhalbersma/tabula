//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_LABELS_OTHELLO_HPP
#define LUDI_GEOM_DETAIL_LABELS_OTHELLO_HPP

#include <ludi/geom/detail/board.hpp>   // board
#include <ludi/geom/detail/decimal.hpp> // from_decimal, to_decimal
#include <ludi/geom/detail/square.hpp>  // square
#include <stdexcept>                    // invalid_argument
#include <string>                       // string
#include <string_view>                  // string_view

namespace ludi {

// The square's Othello name, such as c4: its column lettered from the left and its row numbered from the top.
template<board B>
[[nodiscard]] constexpr auto to_othello(B const& b, square sq)
        -> std::string
{
        auto const bounds = b.region.bounding_rect();
        auto const top    = bounds.offset.rank + bounds.height() - 1;
        return static_cast<char>('a' + (sq.file - bounds.offset.file)) + detail::to_decimal(top - sq.rank + 1);
}

// The square an Othello name such as c4 gives on the board.
template<board B>
[[nodiscard]] constexpr auto from_othello(B const& b, std::string_view name)
        -> square
{
        if (name.empty() or name.front() < 'a' or 'z' < name.front()) {
                throw std::invalid_argument("an Othello name starts with a column letter from a to z");
        }
        auto const bounds = b.region.bounding_rect();
        auto const top    = bounds.offset.rank + bounds.height() - 1;
        return {.file = bounds.offset.file + (name.front() - 'a'), .rank = top - detail::from_decimal(name.substr(1)) + 1};
}

} // namespace ludi

#endif // LUDI_GEOM_DETAIL_LABELS_OTHELLO_HPP
