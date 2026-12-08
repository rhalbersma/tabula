//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_SHOGI_HPP
#define TABULA_SHOGI_HPP

#include <tabula/board.hpp>          // board
#include <tabula/detail/decimal.hpp> // from_decimal, to_decimal
#include <tabula/square.hpp>         // square
#include <stdexcept>                 // invalid_argument
#include <string>                    // string
#include <string_view>               // string_view

namespace tabula {

// The square's shogi name, such as 7f: its file numbered from the right and its rank lettered from the top.
template<board B>
[[nodiscard]] constexpr auto to_shogi(B const& b, square sq)
        -> std::string
{
        auto const bounds = b.region.bounding_rect();
        return detail::to_decimal(bounds.top_right.file - sq.file + 1) + static_cast<char>('a' + (bounds.top_right.rank - sq.rank));
}

// The square a shogi name such as 7f gives on the board.
template<board B>
[[nodiscard]] constexpr auto from_shogi(B const& b, std::string_view name)
        -> square
{
        if (name.empty() or name.back() < 'a' or 'z' < name.back()) {
                throw std::invalid_argument("a shogi name ends with a rank letter from a to z");
        }
        auto const bounds = b.region.bounding_rect();
        return {.file = bounds.top_right.file + 1 - detail::from_decimal(name.substr(0, name.size() - 1)), .rank = bounds.top_right.rank - (name.back() - 'a')};
}

} // namespace tabula

#endif // TABULA_SHOGI_HPP
