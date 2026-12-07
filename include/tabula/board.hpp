//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_BOARD_HPP
#define TABULA_BOARD_HPP

#include <tabula/compass.hpp>    // basic_compass
#include <tabula/concepts.hpp>   // chequered
#include <tabula/dihedral.hpp>   // d4c, d8, dihedral
#include <tabula/embedding.hpp>  // basic_embedding
#include <tabula/functional.hpp> // operator*, swap
#include <tabula/grids.hpp>      // chequer, rectangle
#include <tabula/padding.hpp>    // padding
#include <tabula/region.hpp>     // parity, region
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
#include <type_traits>           // remove_cvref_t
#include <utility>               // to_underlying

namespace tabula {

// What a game says about its board: its squares and their colour, the padding around them and where numbering starts.
struct board
{
        tabula::region region;
        tabula::padding padding = {};
        dihedral origin         = dihedral::identity;

        [[nodiscard]] friend constexpr auto operator==(board const&, board const&) noexcept -> bool = default;
};

namespace detail {

// What a board spec determines before any table: its grid, its orientation and its embedding.
template<board B>
struct board_geometry
{
        static constexpr auto spec = B;

        static_assert(B.region.is_well_formed(), "a region's terms are ordered, start at a1 and cut squares in one notation");

        static constexpr auto grid = [] -> auto {
                if constexpr (B.region.is_chequered) {
                        return chequer{.width = B.region.width(), .height = B.region.height(), .parity = B.region.parity == parity::odd ? 1 : 0};
                } else {
                        return rectangle{.width = B.region.width(), .height = B.region.height()};
                }
        }();

        static_assert(B.region.is_on(grid), "a region names a square that is not a playable square of the board");

        using origin_type = std::remove_cvref_t<decltype(std::get<std::to_underlying(B.origin)>(group::d8))>;

        // The squares of the bounding box outside the region, with numbers counted from the game's origin.
        struct origin_lake
        {
                [[nodiscard]] constexpr auto operator()(basic_square<grid> square) const noexcept
                {
                        return not B.region.contains(square.file, square.rank, origin_type()(square).index() + 1);
                }
        };

        // The group D8, its four orientations that keep ranks as rows first, so a tie never transposes the board.
        static constexpr auto orientations = std::tuple_cat(group::d4c, transform(group::d4c, [](auto g) { return swap * g; }));

        static constexpr auto orientation = std::get<min_element(transform(orientations, [](auto g) {
                return basic_embedding<grid, origin_lake, B.padding, decltype(g * origin_type())>::valid_size;
        }))>(orientations);
        using embedding                   = basic_embedding<grid, origin_lake, B.padding, decltype(orientation * origin_type())>;

        static constexpr auto padded_grid = embedding::grid.pad(B.padding);
};

// A board whose every square is playable has no parity.
template<board B, bool IsChequered = B.region.is_chequered>
struct board_parity : board_geometry<B>
{};

template<board B>
struct board_parity<B, true> : board_geometry<B>
{
        static constexpr auto parity        = B.region.parity;
        static constexpr auto padded_parity = board_geometry<B>::padded_grid.parity == 1 ? tabula::parity::odd : tabula::parity::even;
};

} // namespace detail

// The tables a board spec determines, shared by every spec that compares equal.
template<board B>
struct basic_board : detail::board_parity<B>
{
private:
        using geometry = detail::board_geometry<B>;
        using typename geometry::origin_lake;
        using typename geometry::origin_type;

public:
        using geometry::grid;
        using geometry::orientation;
        using geometry::orientations;
        using geometry::padded_grid;
        using geometry::spec;
        using typename geometry::embedding;

        [[nodiscard]] static constexpr auto pad(basic_square<grid> s) noexcept
        {
                return embedding::pad(s);
        }

        [[nodiscard]] static constexpr auto pad(basic_vector<grid> v) noexcept
        {
                return embedding::pad(v);
        }

        [[nodiscard]] static constexpr auto is_valid(basic_square<grid> square) noexcept
        {
                return grid.is_valid(square) and not origin_lake()(square);
        }

        using embedding_table_type = std::array<std::optional<int>, grid.size()>;

        static constexpr auto embedding_table = [] -> embedding_table_type {
                auto table = embedding_table_type{};
                for (auto const index : std::views::iota(0, grid.size())) {
                        auto const [file, rank] = grid.coordinates(index);
                        if (auto const square = basic_square<grid>(file, rank); is_valid(square)) {
                                table[static_cast<std::size_t>(index)] = pad(square).index();
                        }
                }
                return table;
        }();

        using square_table_type = std::array<std::optional<basic_square<grid>>, grid.size()>;

        // Indexed by numeric notation less 1, which counts every square of the grid, lakes included.
        static constexpr auto numeric_table = [] -> square_table_type {
                auto table = square_table_type{};
                for (auto const index : std::views::iota(0, grid.size())) {
                        auto const [file, rank] = grid.coordinates(index);
                        if (auto const square = basic_square<grid>(file, rank); is_valid(square)) {
                                table[static_cast<std::size_t>(origin_type()(square).index())] = square;
                        }
                }
                return table;
        }();

        using unembedding_table_type = std::array<std::optional<basic_square<grid>>, padded_grid.size()>;

        static constexpr auto unembedding_table = [] -> unembedding_table_type {
                auto table = unembedding_table_type{};
                for (auto const index : std::views::iota(0, grid.size())) {
                        auto const [file, rank] = grid.coordinates(index);
                        if (auto const square = basic_square<grid>(file, rank); is_valid(square)) {
                                table[static_cast<std::size_t>(pad(square).index())] = square;
                        }
                }
                return table;
        }();

        static constexpr auto width  = grid.width;
        static constexpr auto height = grid.height;
        static constexpr auto size   = grid.size();

        static constexpr auto padded_width  = padded_grid.width;
        static constexpr auto padded_height = padded_grid.height;
        static constexpr auto padded_size   = padded_grid.size();

        static constexpr auto valid_size = embedding::valid_size;

        static constexpr auto is_chequered = chequered<grid>;

        static constexpr auto square(int file, int rank) noexcept
                -> basic_square<grid>
        {
                return {file, rank};
        }

        // The bit that represents the square.
        [[nodiscard]] static constexpr auto to_embedded(basic_square<grid> square) noexcept
        {
                assert(square.is_valid());
                auto const& bit = embedding_table[static_cast<std::size_t>(square.index())];
                assert(bit.has_value());
                return *bit;
        }

        // The square's number in numeric notation, counted from 1 at the game's origin.
        [[nodiscard]] static constexpr auto to_numeric(basic_square<grid> square) noexcept
        {
                return origin_type()(square).index() + 1;
        }

        // The square that the bit represents, which must be one that to_embedded returns.
        [[nodiscard]] static constexpr auto from_embedded(int index) noexcept
                -> basic_square<grid>
        {
                assert(0 <= index and index < padded_size);
                auto const& square = unembedding_table[static_cast<std::size_t>(index)];
                assert(square.has_value());
                return *square;
        }

        // The square with this number in numeric notation, which must not be a lake.
        [[nodiscard]] static constexpr auto from_numeric(int number) noexcept
                -> basic_square<grid>
        {
                assert(1 <= number and number <= size);
                auto const& square = numeric_table[static_cast<std::size_t>(number - 1)];
                assert(square.has_value());
                return *square;
        }

        // The square with this name in algebraic notation, such as b10, which must name a square that is not a lake.
        [[nodiscard]] static constexpr auto from_algebraic(std::string_view name) noexcept
                -> basic_square<grid>
        {
                assert(name.size() >= 2 and 'a' <= name.front() and name.front() < 'a' + width);
                auto rank                          = 0;
                auto const tail                    = name.substr(1);
                [[maybe_unused]] auto const parsed = std::from_chars(tail.data(), tail.data() + tail.size(), rank);
                assert(parsed.ec == std::errc{} and parsed.ptr == tail.data() + tail.size() and 1 <= rank and rank <= height);
                auto const square = basic_square<grid>(name.front() - 'a', rank - 1);
                assert(is_valid(square));
                return square;
        }

        // The square's name in algebraic notation, such as b10.
        [[nodiscard]] static constexpr auto to_algebraic(basic_square<grid> square)
                -> std::string
        {
                auto name               = std::array<char, 2 + std::numeric_limits<int>::digits10>{};
                name.front()            = static_cast<char>('a' + square.file);
                auto const [end, error] = std::to_chars(name.data() + 1, name.data() + name.size(), square.rank + 1);
                assert(error == std::errc{});
                return {name.data(), end};
        }

        static constexpr auto strides = [] -> std::array<int, std::size(basic_compass<grid>::directions)> {
                using compass = basic_compass<grid>;
                std::array<int, std::size(compass::directions)> table;
                for (auto index = 0UZ; auto const direction : compass::directions) {
                        table[index++] = pad(direction).stride();
                }
                return table;
        }();
};

} // namespace tabula

#endif // TABULA_BOARD_HPP
