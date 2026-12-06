//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_BOARD_HPP
#define TABULA_BOARD_HPP

#include <tabula/compass.hpp>    // basic_compass
#include <tabula/concepts.hpp>   // chequered
#include <tabula/dihedral.hpp>   // d4c
#include <tabula/embedding.hpp>  // basic_embedding
#include <tabula/functional.hpp> // idem, operator*, swap
#include <tabula/padding.hpp>    // padding
#include <tabula/square.hpp>     // basic_square
#include <tabula/tuple.hpp>      // min_element, transform
#include <tabula/vector.hpp>     // basic_vector
#include <array>                 // array
#include <cassert>               // assert
#include <charconv>              // from_chars, to_chars
#include <cstddef>               // size_t
#include <limits>                // numeric_limits
#include <optional>              // optional
#include <ranges>                // views
#include <string>                // string
#include <string_view>           // string_view
#include <system_error>          // errc
#include <tuple>                 // get, tuple_cat

namespace tabula {

// Origin turns a1 to where the game's notation starts numbering, and every orientation tried is composed onto it.
template<auto Grid, class Lake, padding Padding, class Origin = decltype(idem)>
struct basic_board
{
        // The lake with any square it names by number resolved at the game's origin, as the embedding needs it.
        struct origin_lake
        {
                [[nodiscard]] constexpr auto operator()(basic_square<Grid> square) const noexcept
                {
                        return Lake()(square, Origin()(square).index() + 1);
                }
        };

        static_assert(Lake::is_on(Grid), "a lake names a square that is not a playable square of the board");

        // The group D8, its four orientations that keep ranks as rows first, so a tie never transposes the board.
        static constexpr auto orientations = std::tuple_cat(group::d4c, transform(group::d4c, [](auto g) { return swap * g; }));

        static constexpr auto orientation = std::get<min_element(transform(orientations, [](auto g) {
                return basic_embedding<Grid, origin_lake, Padding, decltype(g * Origin())>::valid_size;
        }))>(orientations);
        using embedding                   = basic_embedding<Grid, origin_lake, Padding, decltype(orientation * Origin())>;

        static constexpr auto padded_grid = embedding::grid.pad(Padding);

        [[nodiscard]] static constexpr auto pad(basic_square<Grid> s) noexcept
        {
                return embedding::pad(s);
        }

        [[nodiscard]] static constexpr auto pad(basic_vector<Grid> v) noexcept
        {
                return embedding::pad(v);
        }

        [[nodiscard]] static constexpr auto is_valid(basic_square<Grid> square) noexcept
        {
                return Grid.is_valid(square) and not origin_lake()(square);
        }

        using embedding_table_type = std::array<std::optional<int>, Grid.size()>;

        static constexpr auto embedding_table = [] -> embedding_table_type {
                auto table = embedding_table_type{};
                for (auto const index : std::views::iota(0, Grid.size())) {
                        auto const [file, rank] = Grid.coordinates(index);
                        if (auto const square = basic_square<Grid>(file, rank); is_valid(square)) {
                                table[static_cast<std::size_t>(index)] = pad(square).index();
                        }
                }
                return table;
        }();

        using square_table_type = std::array<std::optional<basic_square<Grid>>, Grid.size()>;

        // Indexed by numeric notation less 1, which counts every square of the grid, lakes included.
        static constexpr auto numeric_table = [] -> square_table_type {
                auto table = square_table_type{};
                for (auto const index : std::views::iota(0, Grid.size())) {
                        auto const [file, rank] = Grid.coordinates(index);
                        if (auto const square = basic_square<Grid>(file, rank); is_valid(square)) {
                                table[static_cast<std::size_t>(Origin()(square).index())] = square;
                        }
                }
                return table;
        }();

        using unembedding_table_type = std::array<std::optional<basic_square<Grid>>, padded_grid.size()>;

        static constexpr auto unembedding_table = [] -> unembedding_table_type {
                auto table = unembedding_table_type{};
                for (auto const index : std::views::iota(0, Grid.size())) {
                        auto const [file, rank] = Grid.coordinates(index);
                        if (auto const square = basic_square<Grid>(file, rank); is_valid(square)) {
                                table[static_cast<std::size_t>(pad(square).index())] = square;
                        }
                }
                return table;
        }();

public:
        static constexpr auto grid = Grid;

        static constexpr auto width  = Grid.width;
        static constexpr auto height = Grid.height;
        static constexpr auto size   = Grid.size();

        static constexpr auto padded_width  = padded_grid.width;
        static constexpr auto padded_height = padded_grid.height;
        static constexpr auto padded_size   = padded_grid.size();

        static constexpr auto valid_size = embedding::valid_size;

        static constexpr auto is_chequered = chequered<Grid>;

        static constexpr auto parity() noexcept
                requires chequered<grid>
        {
                return Grid.parity;
        }

        static constexpr auto padded_parity() noexcept
                requires chequered<padded_grid>
        {
                return padded_grid.parity;
        }

        static constexpr auto square(int file, int rank) noexcept
                -> basic_square<Grid>
        {
                return {file, rank};
        }

        // The bit that represents the square.
        [[nodiscard]] static constexpr auto to_embedded(basic_square<Grid> square) noexcept
        {
                assert(square.is_valid());
                auto const& bit = embedding_table[static_cast<std::size_t>(square.index())];
                assert(bit.has_value());
                return *bit;
        }

        // The square's number in numeric notation, counted from 1 at the game's origin.
        [[nodiscard]] static constexpr auto to_numeric(basic_square<Grid> square) noexcept
        {
                return Origin()(square).index() + 1;
        }

        // The square that the bit represents, which must be one that to_embedded returns.
        [[nodiscard]] static constexpr auto from_embedded(int index) noexcept
                -> basic_square<Grid>
        {
                assert(0 <= index and index < padded_size);
                auto const& square = unembedding_table[static_cast<std::size_t>(index)];
                assert(square.has_value());
                return *square;
        }

        // The square with this number in numeric notation, which must not be a lake.
        [[nodiscard]] static constexpr auto from_numeric(int number) noexcept
                -> basic_square<Grid>
        {
                assert(1 <= number and number <= size);
                auto const& square = numeric_table[static_cast<std::size_t>(number - 1)];
                assert(square.has_value());
                return *square;
        }

        // The square with this name in algebraic notation, such as b10, which must name a square that is not a lake.
        [[nodiscard]] static constexpr auto from_algebraic(std::string_view name) noexcept
                -> basic_square<Grid>
        {
                assert(name.size() >= 2 and 'a' <= name.front() and name.front() < 'a' + width);
                auto rank                          = 0;
                auto const tail                    = name.substr(1);
                [[maybe_unused]] auto const parsed = std::from_chars(tail.data(), tail.data() + tail.size(), rank);
                assert(parsed.ec == std::errc{} and parsed.ptr == tail.data() + tail.size() and 1 <= rank and rank <= height);
                auto const square = basic_square<Grid>(name.front() - 'a', rank - 1);
                assert(is_valid(square));
                return square;
        }

        // The square's name in algebraic notation, such as b10.
        [[nodiscard]] static constexpr auto to_algebraic(basic_square<Grid> square)
                -> std::string
        {
                auto name               = std::array<char, 2 + std::numeric_limits<int>::digits10>{};
                name.front()            = static_cast<char>('a' + square.file);
                auto const [end, error] = std::to_chars(name.data() + 1, name.data() + name.size(), square.rank + 1);
                assert(error == std::errc{});
                return {name.data(), end};
        }

        static constexpr auto strides = [] -> std::array<int, std::size(basic_compass<Grid>::directions)> {
                using compass = basic_compass<Grid>;
                std::array<int, std::size(compass::directions)> table;
                for (auto index = 0UZ; auto const direction : compass::directions) {
                        table[index++] = pad(direction).stride();
                }
                return table;
        }();
};

} // namespace tabula

#endif // TABULA_BOARD_HPP
