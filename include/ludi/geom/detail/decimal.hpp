//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_DECIMAL_HPP
#define LUDI_GEOM_DETAIL_DECIMAL_HPP

#include <stdexcept>   // invalid_argument
#include <string>      // string
#include <string_view> // string_view

namespace ludi::detail {

inline constexpr auto decimal_base = 10;

// The digits of a number from 1, as a label writes a rank or a column.
[[nodiscard]] constexpr auto to_decimal(int number)
        -> std::string
{
        if (number < 1) {
                throw std::invalid_argument("a label counts from 1");
        }
        auto digits = std::string();
        for (; number > 0; number /= decimal_base) {
                digits.insert(digits.begin(), static_cast<char>('0' + (number % decimal_base)));
        }
        return digits;
}

// The number from 1 that a label's digits spell, with no sign, no leading zero and nothing after them.
[[nodiscard]] constexpr auto from_decimal(std::string_view digits)
        -> int
{
        if (digits.empty() or digits.front() == '0') {
                throw std::invalid_argument("a label's number is written from 1 without leading zeros");
        }
        auto number = 0;
        for (auto const digit : digits) {
                if (digit < '0' or '9' < digit) {
                        throw std::invalid_argument("a label's number is written in decimal digits");
                }
                number = (number * decimal_base) + (digit - '0');
        }
        return number;
}

} // namespace ludi::detail

#endif // LUDI_GEOM_DETAIL_DECIMAL_HPP
