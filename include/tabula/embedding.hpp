//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_EMBEDDING_HPP
#define TABULA_EMBEDDING_HPP

#include <tabula/concepts.hpp>   // chequered
#include <tabula/dihedral.hpp>   // d8
#include <tabula/functional.hpp> // flip, idem, operator*
#include <tabula/padding.hpp>    // padding
#include <tabula/square.hpp>     // basic_square
#include <tabula/vector.hpp>     // basic_vector
#include <algorithm>             // max, min
#include <ranges>                // iota
#include <tuple>                 // get

namespace tabula {

// A chequered grid numbers from the top left as draughts does, and any other grid from a1 as chess does.
template<auto Grid>
inline constexpr auto home_orientation = [] {
        if constexpr (chequered<Grid>) {
                return flip;
        } else {
                return idem;
        }
}();

// Squares and lakes are given on Grid, and only the padded embedding sees them through the orientation.
template<auto Grid, class Lake, padding Padding, int Orientation = 0>
class basic_embedding
{
        static constexpr auto orientation = std::get<Orientation>(group::d8) * home_orientation<Grid>;

        [[nodiscard]] static constexpr auto is_valid(basic_square<Grid> square) noexcept
        {
                return Grid.is_valid(square) and not Lake()(square);
        }

public:
        static constexpr auto grid = orientation(Grid);
        using lake_type            = Lake;

        [[nodiscard]] static constexpr auto pad(basic_square<Grid> s) noexcept
        {
                return orientation(s).template pad<Padding>();
        }

        [[nodiscard]] static constexpr auto pad(basic_vector<Grid> v) noexcept
        {
                return orientation(v).template pad<Padding>();
        }

        // The span from the lowest to the highest padded index of a valid square, which an orientation may reorder.
        static constexpr auto valid_size = [] {
                auto first = 0;
                auto last  = -1;
                for (auto index : std::views::iota(0, Grid.size())) {
                        auto const [file, rank] = Grid.coordinates(index);
                        if (auto const square = basic_square<Grid>{file, rank}; is_valid(square)) {
                                auto const padded = pad(square).index();
                                first             = last < first ? padded : std::min(first, padded);
                                last              = std::max(last, padded);
                        }
                }
                return last - first + 1;
        }();
};

} // namespace tabula

#endif // TABULA_EMBEDDING_HPP
