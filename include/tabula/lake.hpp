//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_LAKE_HPP
#define TABULA_LAKE_HPP

#include <charconv> // from_chars
#include <concepts> // same_as
#include <cstddef>  // size_t
#include <utility>  // pair

namespace tabula {

using square_ = std::pair<int, int>;

// A square named by its number in the game's numeric notation, which a lake keeps.
struct square_number
{
        int value;
};

template<class T>
concept lake_square = std::same_as<T, square_> or std::same_as<T, square_number>;

template<lake_square auto... Squares>
struct basic_lake
{
        [[nodiscard]] constexpr auto operator()(auto square [[maybe_unused]], int number [[maybe_unused]]) const noexcept
        {
                return (... || is_named(Squares, square, number));
        }

private:
        [[nodiscard]] static constexpr auto is_named(square_ name, auto square, int) noexcept
        {
                return square == decltype(square){name.first, name.second};
        }

        [[nodiscard]] static constexpr auto is_named(square_number name, auto, int number) noexcept
        {
                return number == name.value;
        }
};

inline namespace literals {
inline namespace square_literals {

[[nodiscard]] constexpr auto operator""_sq(const char* str, std::size_t n) noexcept
        -> square_
{
        auto const file = str[0];
        auto rank       = 0;
        std::from_chars(str + 1, str + n, rank);
        return {file - 'a', rank - 1};
}

[[nodiscard]] constexpr auto operator""_sq(unsigned long long number) noexcept
        -> square_number
{
        return {static_cast<int>(number)};
}

} // namespace square_literals
} // namespace literals
} // namespace tabula

#endif // TABULA_LAKE_HPP
