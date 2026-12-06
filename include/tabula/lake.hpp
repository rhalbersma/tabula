//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_LAKE_HPP
#define TABULA_LAKE_HPP

#include <charconv>     // from_chars
#include <cstddef>      // size_t
#include <stdexcept>    // invalid_argument
#include <system_error> // errc
#include <utility>      // pair

namespace tabula {

// A lake's square, named by its number in numeric notation, such as 32, or in algebraic notation, such as "c5".
struct lake_square
{
        int file   = -1;
        int rank   = -1;
        int number = 0;

        // NOLINTNEXTLINE(misc-explicit-constructor): basic_lake<32> spells a lake by number
        consteval lake_square(int n)
                : number(n)
        {
                if (n < 1) {
                        throw std::invalid_argument("a square's number counts from 1");
                }
        }

        template<std::size_t N>
        // NOLINTNEXTLINE(misc-explicit-constructor, modernize-avoid-c-arrays): basic_lake<"c5"> spells a lake by name
        consteval lake_square(char const (&name)[N])
                : file(name[0] - 'a')
                , rank(0)
        {
                auto const last   = name + N - 1;
                auto const parsed = std::from_chars(name + 1, last, rank);
                if (name[0] < 'a' or 'z' < name[0] or parsed.ec != std::errc{} or parsed.ptr != last or rank < 1) {
                        throw std::invalid_argument("a square's name is a file letter and a rank from 1");
                }
                rank -= 1;
        }

        [[nodiscard]] constexpr auto is_numbered() const noexcept
        {
                return number != 0;
        }
};

// A lake names its squares in one notation, all by number or all by name.
template<lake_square... Squares>
        requires ((... and Squares.is_numbered()) or (... and not Squares.is_numbered()))
struct basic_lake
{
        // Whether each square is a playable square of the grid, by a number up to its size or by a name on it.
        [[nodiscard]] static constexpr auto is_on(auto grid [[maybe_unused]]) noexcept
        {
                return (... and (Squares.is_numbered() ? Squares.number <= grid.size() : grid.is_valid(std::pair{Squares.file, Squares.rank})));
        }

        [[nodiscard]] constexpr auto operator()(auto square [[maybe_unused]], int number [[maybe_unused]]) const noexcept
        {
                return (... or (Squares.is_numbered() ? number == Squares.number : square.file == Squares.file and square.rank == Squares.rank));
        }
};

} // namespace tabula

#endif // TABULA_LAKE_HPP
