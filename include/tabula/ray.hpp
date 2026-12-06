//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_RAY_HPP
#define TABULA_RAY_HPP

#include <tabula/compass.hpp> // basic_compass
#include <tabula/square.hpp>  // basic_square
#include <algorithm>          // max
#include <array>              // array
#include <cassert>            // assert
#include <cstddef>            // size_t
#include <iterator>           // size
#include <ranges>             // iota
#include <span>               // span

namespace tabula {

// The embedded bits a slider passes from a square in one compass direction, nearest first, up to the first invalid square.
template<class Board>
class basic_rays
{
        static constexpr auto grid = Board::grid;
        using compass              = basic_compass<grid>;
        using square_type          = basic_square<grid>;

        static constexpr auto directions = std::size(compass::directions);

        // No step moves less than one file or rank, so no ray outruns the board's longer side.
        static constexpr auto capacity = static_cast<std::size_t>(std::max(grid.width, grid.height) - 1);

        struct ray
        {
                std::array<int, capacity> bits{};
                std::size_t length = 0;
        };

        using table_type = std::array<std::array<ray, directions>, static_cast<std::size_t>(grid.size())>;

        static constexpr auto table = [] -> table_type {
                auto result = table_type{};
                for (auto const index : std::views::iota(0, grid.size())) {
                        auto const [file, rank] = grid.coordinates(index);
                        auto const from         = square_type{file, rank};
                        if (not Board::is_valid(from)) {
                                continue;
                        }
                        for (auto const direction : std::views::iota(0UZ, directions)) {
                                auto& r = result[static_cast<std::size_t>(index)][direction];
                                for (auto to = from + compass::directions[direction]; Board::is_valid(to); to += compass::directions[direction]) {
                                        r.bits[r.length++] = Board::to_embedded(to);
                                }
                        }
                }
                return result;
        }();

public:
        [[nodiscard]] static constexpr auto operator()(square_type from, std::size_t direction) noexcept
                -> std::span<int const>
        {
                assert(Board::is_valid(from));
                assert(direction < directions);
                auto const& r = table[static_cast<std::size_t>(from.index())][direction];
                return {r.bits.data(), r.length};
        }
};

template<class Board>
inline constexpr auto rays = basic_rays<Board>{};

} // namespace tabula

#endif // TABULA_RAY_HPP
