//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_LABELS_ALGEBRAIC_HPP
#define LUDI_GEOM_DETAIL_LABELS_ALGEBRAIC_HPP

#include <ludi/geom/detail/decimal.hpp> // from_decimal, to_decimal
#include <ludi/geom/detail/square.hpp>  // square
#include <stdexcept>                    // invalid_argument
#include <string>                       // string
#include <string_view>                  // string_view

namespace ludi {

// The square a name such as j10 gives: its file lettered and its rank numbered from a1, on any board.
[[nodiscard]] constexpr auto from_algebraic(std::string_view name)
        -> square
{
        if (name.empty() or name.front() < 'a' or 'z' < name.front()) {
                throw std::invalid_argument("an algebraic name starts with a file letter from a to z");
        }
        return {.file = name.front() - 'a', .rank = detail::from_decimal(name.substr(1)) - 1};
}

// The square's algebraic name, such as j10.
[[nodiscard]] constexpr auto to_algebraic(square sq)
        -> std::string
{
        if (sq.file < 0 or 'z' - 'a' < sq.file) {
                throw std::invalid_argument("an algebraic name letters files from a to z");
        }
        return static_cast<char>('a' + sq.file) + detail::to_decimal(sq.rank + 1);
}

} // namespace ludi

#endif // LUDI_GEOM_DETAIL_LABELS_ALGEBRAIC_HPP
