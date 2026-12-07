//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_RAY_HPP
#define TABULA_RAY_HPP

#include <tabula/board.hpp>   // basic_board, board_spec
#include <tabula/compass.hpp> // basic_compass
#include <tabula/square.hpp>  // basic_square
#include <algorithm>          // max
#include <array>              // array
#include <cstddef>            // size_t
#include <iterator>           // size
#include <ranges>             // iota
#include <span>               // span

namespace tabula {
namespace detail {

// The embedded bits a slider passes in one direction, nearest first, up to the first invalid square.
template<std::size_t Capacity>
struct basic_ray_bits
{
        std::array<int, Capacity> bits{};
        std::size_t length = 0;
};

template<class Board>
[[nodiscard]] constexpr auto make_ray_bits() noexcept
{
        using compass             = basic_compass<Board::grid>;
        constexpr auto directions = std::size(compass::directions);
        // No step moves less than one file or rank, so no ray outruns the board's longer side.
        constexpr auto capacity    = static_cast<std::size_t>(std::max(Board::width, Board::height) - 1);
        constexpr auto padded_size = static_cast<std::size_t>(Board::padded_size);
        using table_type           = std::array<std::array<basic_ray_bits<capacity>, padded_size>, directions>;

        auto table = table_type{};
        for (auto const index : std::views::iota(0, Board::size)) {
                auto const [file, rank] = Board::grid.coordinates(index);
                auto const from         = basic_square<Board::grid>{file, rank};
                if (not Board::is_valid(from)) {
                        continue;
                }
                for (auto const direction : std::views::iota(0UZ, directions)) {
                        auto& ray = table[direction][static_cast<std::size_t>(Board::to_embedded(from))];
                        for (auto to = from + compass::directions[direction]; Board::is_valid(to); to += compass::directions[direction]) {
                                ray.bits[ray.length++] = Board::to_embedded(to);
                        }
                }
        }
        return table;
}

// The storage that rays<B> views, indexed as it is; built on first use.
template<board_spec auto B>
inline constexpr auto ray_bits = make_ray_bits<basic_board<B>>();

template<board_spec auto B>
[[nodiscard]] constexpr auto make_rays() noexcept
{
        auto table = std::array<std::array<std::span<int const>, ray_bits<B>[0].size()>, ray_bits<B>.size()>{};
        for (auto const direction : std::views::iota(0UZ, table.size())) {
                for (auto const bit : std::views::iota(0UZ, table[direction].size())) {
                        auto const& ray       = ray_bits<B>[direction][bit];
                        table[direction][bit] = std::span<int const>(ray.bits.data(), ray.length);
                }
        }
        return table;
}

} // namespace detail

// Indexed by compass direction, then by the embedded bit of the square the slider starts from; built on first use.
template<board_spec auto B>
inline constexpr auto rays = detail::make_rays<B>();

} // namespace tabula

#endif // TABULA_RAY_HPP
