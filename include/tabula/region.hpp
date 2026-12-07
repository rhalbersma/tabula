//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_REGION_HPP
#define TABULA_REGION_HPP

#include <tabula/dihedral.hpp> // d8, dihedral
#include <tabula/grids.hpp>    // chequer, rectangle
#include <algorithm>           // all_of, any_of, max, min, none_of
#include <array>               // array
#include <charconv>            // from_chars
#include <cstddef>             // size_t
#include <cstdint>             // int8_t
#include <ranges>              // iota
#include <span>                // span
#include <stdexcept>           // invalid_argument, length_error, out_of_range
#include <system_error>        // errc
#include <tuple>               // get
#include <utility>             // index_sequence, make_index_sequence, pair, to_underlying

namespace tabula {

// A square's place on a board, counted from a1.
struct coordinates
{
        int file = 0;
        int rank = 0;

        [[nodiscard]] friend constexpr auto operator==(coordinates const&, coordinates const&) noexcept -> bool = default;
};

// A block of squares from its lower-left to its upper-right corner, both included.
struct rect
{
        coordinates lower_left;
        coordinates upper_right;

        constexpr rect() = default;

        // The width comes first: rect{10, 8} is ten files by eight ranks, from a1.
        constexpr rect(int width, int height) noexcept
                : rect(coordinates{.file = 0, .rank = 0}, coordinates{.file = width - 1, .rank = height - 1})
        {}

        // One square, by its coordinates.
        explicit constexpr rect(coordinates square) noexcept
                : rect(square, square)
        {}

        template<std::size_t N, std::size_t M>
        // NOLINTNEXTLINE(modernize-avoid-c-arrays): rect{"c5", "d6"} spells a block by its corners
        constexpr rect(char const (&lower_left_name)[N], char const (&upper_right_name)[M])
                : rect(parse(lower_left_name), parse(upper_right_name))
        {}

        [[nodiscard]] friend constexpr auto operator==(rect const&, rect const&) noexcept -> bool = default;

        [[nodiscard]] constexpr auto is_ordered() const noexcept
        {
                return lower_left.file <= upper_right.file and lower_left.rank <= upper_right.rank;
        }

        [[nodiscard]] constexpr auto is_square() const noexcept
        {
                return lower_left == upper_right;
        }

        [[nodiscard]] constexpr auto contains(int file, int rank) const noexcept
        {
                return lower_left.file <= file and file <= upper_right.file and lower_left.rank <= rank and rank <= upper_right.rank;
        }

private:
        // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): lower left before upper right, as both public constructors write them
        constexpr rect(coordinates lower_left_corner, coordinates upper_right_corner) noexcept
                : lower_left(lower_left_corner)
                , upper_right(upper_right_corner)
        {}

        template<std::size_t N>
        // NOLINTNEXTLINE(modernize-avoid-c-arrays): a name in algebraic notation, such as "c5"
        [[nodiscard]] static constexpr auto parse(char const (&name)[N])
                -> coordinates
        {
                auto rank         = 0;
                auto const last   = name + N - 1;
                auto const parsed = std::from_chars(name + 1, last, rank);
                if (name[0] < 'a' or 'z' < name[0] or parsed.ec != std::errc{} or parsed.ptr != last or rank < 1) {
                        throw std::invalid_argument("a square's name is a file letter and a rank from 1");
                }
                return {.file = name[0] - 'a', .rank = rank - 1};
        }
};

// The playable squares: every square, or one colour of a chequer, whose underlying 0 or 1 is the chequer's parity.
enum class coloring : std::int8_t
{
        none = -1,
        even = 0,
        odd  = 1, // a1 is playable, as in international draughts
};

// A block from a1 whose playable squares are one colour of a chequer, numbered from its origin.
struct cheq
{
        rect area;
        tabula::coloring coloring = tabula::coloring::odd;
        dihedral origin           = dihedral::mirror_vertical;

        // The width comes first, as for a rect, a1 is playable unless coloured even, and numbers start at the top left.
        constexpr cheq(int width, int height, tabula::coloring c = tabula::coloring::odd, dihedral o = dihedral::mirror_vertical)
                : area(width, height)
                , coloring(c)
                , origin(o)
        {
                if (c == tabula::coloring::none) {
                        throw std::invalid_argument("a chequered block is coloured even or odd: an uncoloured one is a rect");
                }
        }

        [[nodiscard]] friend constexpr auto operator==(cheq const&, cheq const&) noexcept -> bool = default;
};

// One rect added to a region or cut from it.
struct region_term
{
        bool is_added = true;
        rect area;

        [[nodiscard]] friend constexpr auto operator==(region_term const&, region_term const&) noexcept -> bool = default;
};

struct region;

[[nodiscard]] constexpr auto operator+(region lhs, rect rhs) -> region;
[[nodiscard]] constexpr auto operator-(region lhs, rect rhs) -> region;
[[nodiscard]] constexpr auto operator-(region lhs, int number) -> region;

// The squares of a board: the union of the added terms less the union of the cut ones, whatever their order.
struct region
{
        static constexpr auto capacity = 4UZ;

        std::array<region_term, capacity> terms{};
        std::size_t size = 0;

        tabula::coloring coloring = tabula::coloring::none;
        dihedral origin           = dihedral::identity;
        bool is_numbered          = false;

        constexpr region() = default;

        // NOLINTNEXTLINE(misc-explicit-constructor): board{.region = rect{8, 8}} spells a board by its one block, numbered from a1
        constexpr region(rect area, dihedral o = dihedral::identity)
                : origin(o)
        {
                push({.is_added = true, .area = area});
        }

        // NOLINTNEXTLINE(misc-explicit-constructor): board{.region = cheq{10, 10}} spells a board by its one block
        constexpr region(cheq block)
                : coloring(block.coloring)
                , origin(block.origin)
        {
                push({.is_added = true, .area = block.area});
        }

        [[nodiscard]] friend constexpr auto operator==(region const&, region const&) noexcept -> bool = default;

        [[nodiscard]] constexpr auto used() const noexcept
        {
                return std::span(terms.data(), size);
        }

        // Whether a square of the bounding box belongs to the region.
        [[nodiscard]] constexpr auto contains(int file, int rank) const noexcept
        {
                auto const covers = [=](region_term const& term) -> bool {
                        return term.area.contains(file, rank);
                };
                auto const terms_used = used();
                return std::ranges::any_of(terms_used, [=](region_term const& term) -> bool { return term.is_added and covers(term); }) and
                       std::ranges::none_of(terms_used, [=](region_term const& term) -> bool { return not term.is_added and covers(term); });
        }

        // The width of the bounding box of the added terms, which starts at a1.
        [[nodiscard]] constexpr auto width() const noexcept
        {
                auto files = 0;
                for (auto const& term : used()) {
                        if (term.is_added) {
                                files = std::max(files, 1 + term.area.upper_right.file);
                        }
                }
                return files;
        }

        // The height of the bounding box of the added terms, which starts at a1.
        [[nodiscard]] constexpr auto height() const noexcept
        {
                auto ranks = 0;
                for (auto const& term : used()) {
                        if (term.is_added) {
                                ranks = std::max(ranks, 1 + term.area.upper_right.rank);
                        }
                }
                return ranks;
        }

        // Whether the terms are ordered rects and the added ones start at a1.
        [[nodiscard]] constexpr auto is_well_formed() const noexcept
        {
                auto low_file  = 0;
                auto low_rank  = 0;
                auto any_added = false;
                for (auto const& term : used()) {
                        if (not term.area.is_ordered()) {
                                return false;
                        }
                        if (term.is_added) {
                                low_file  = any_added ? std::min(low_file, term.area.lower_left.file) : term.area.lower_left.file;
                                low_rank  = any_added ? std::min(low_rank, term.area.lower_left.rank) : term.area.lower_left.rank;
                                any_added = true;
                        }
                }
                return any_added and low_file == 0 and low_rank == 0;
        }

        // Whether each rect lies within the grid's bounds, and each single square on a playable one.
        [[nodiscard]] constexpr auto is_on(auto grid) const noexcept
        {
                auto const in_bounds = [=](coordinates corner) -> bool {
                        return 0 <= corner.file and corner.file < grid.width and 0 <= corner.rank and corner.rank < grid.height;
                };
                return std::ranges::all_of(used(), [=](region_term const& term) -> bool {
                        auto const corner = term.area.lower_left;
                        return in_bounds(corner) and in_bounds(term.area.upper_right) and (not term.area.is_square() or grid.is_valid(std::pair{corner.file, corner.rank}));
                });
        }

private:
        friend constexpr auto operator+(region lhs, rect rhs) -> region;
        friend constexpr auto operator-(region lhs, rect rhs) -> region;
        friend constexpr auto operator-(region lhs, int number) -> region;

        // A square that carries its outline along, so that each element of D8 can renumber it.
        template<class Grid>
        struct placed_square
        {
                Grid grid;
                coordinates square;

                [[nodiscard]] constexpr auto flip() const noexcept
                {
                        return placed_square<Grid>{grid.flip(), {.file = square.file, .rank = grid.height - 1 - square.rank}};
                }

                [[nodiscard]] constexpr auto flop() const noexcept
                {
                        return placed_square<Grid>{grid.flop(), {.file = grid.width - 1 - square.file, .rank = square.rank}};
                }

                [[nodiscard]] constexpr auto swap() const noexcept
                {
                        return placed_square<Grid>{grid.swap(), {.file = square.rank, .rank = square.file}};
                }

                [[nodiscard]] constexpr auto index() const noexcept
                {
                        return grid.index(std::pair{square.file, square.rank});
                }
        };

        [[nodiscard]] constexpr auto with_grid(auto f) const
        {
                if (coloring == tabula::coloring::none) {
                        return f(rectangle{.width = width(), .height = height()});
                }
                return f(chequer{.width = width(), .height = height(), .parity = std::to_underlying(coloring)});
        }

        [[nodiscard]] constexpr auto number_on(auto grid, coordinates square) const noexcept
        {
                auto const placed = placed_square<decltype(grid)>{grid, square};
                return [=, this]<std::size_t... I>(std::index_sequence<I...>) -> int {
                        auto number = 0;
                        static_cast<void>(((std::to_underlying(origin) == I and (number = std::get<I>(group::d8)(placed).index() + 1) != 0) or ...));
                        return number;
                }(std::make_index_sequence<std::tuple_size_v<decltype(group::d8)>>{});
        }

        // The square that a number counts to from the origin, on the outline the added terms span so far.
        [[nodiscard]] constexpr auto square_numbered(int number) const
                -> coordinates
        {
                return with_grid([=, this](auto grid) -> coordinates {
                        for (auto const rank : std::views::iota(0, grid.height)) {
                                for (auto const file : std::views::iota(0, grid.width)) {
                                        auto const square = coordinates{.file = file, .rank = rank};
                                        if (grid.is_valid(std::pair{file, rank}) and number_on(grid, square) == number) {
                                                return square;
                                        }
                                }
                        }
                        throw std::out_of_range("a square's number lies beyond the board");
                });
        }

        constexpr auto push(region_term term)
                -> void
        {
                if (size == capacity) {
                        throw std::length_error("a region holds at most four terms");
                }
                terms[size++] = term;
        }
};

[[nodiscard]] constexpr auto operator+(region lhs, rect rhs)
        -> region
{
        if (lhs.is_numbered) {
                throw std::invalid_argument("a region cuts numbered squares from its block, or adds and cuts areas, but not both");
        }
        lhs.push({.is_added = true, .area = rhs});
        return lhs;
}

[[nodiscard]] constexpr auto operator-(region lhs, rect rhs)
        -> region
{
        if (lhs.is_numbered) {
                throw std::invalid_argument("a region cuts numbered squares from its block, or adds and cuts areas, but not both");
        }
        lhs.push({.is_added = false, .area = rhs});
        return lhs;
}

// A number cuts the square it counts to from the region's origin, which only the block that sets the outline fixes.
[[nodiscard]] constexpr auto operator-(region lhs, int number)
        -> region
{
        if (number < 1) {
                throw std::invalid_argument("a square's number counts from 1");
        }
        if (lhs.size > 1 and not lhs.is_numbered) {
                throw std::invalid_argument("a region cuts numbered squares from its block, or adds and cuts areas, but not both");
        }
        lhs.push({.is_added = false, .area = rect(lhs.square_numbered(number))});
        lhs.is_numbered = true;
        return lhs;
}

template<std::size_t N>
// NOLINTNEXTLINE(modernize-avoid-c-arrays): rect{10, 10} + "k9" adds a square by name
[[nodiscard]] constexpr auto operator+(region lhs, char const (&name)[N])
        -> region
{
        return lhs + rect(name, name);
}

template<std::size_t N>
// NOLINTNEXTLINE(modernize-avoid-c-arrays): rect{10, 10} - "j10" cuts a square by name
[[nodiscard]] constexpr auto operator-(region lhs, char const (&name)[N])
        -> region
{
        return lhs - rect(name, name);
}

// A number counts squares on a board that the added terms are still defining.
auto operator+(region lhs, int number) -> region = delete;

// A character is a file letter, not a number: 'j' would cut square 106.
auto operator-(region lhs, char file) -> region = delete;

} // namespace tabula

#endif // TABULA_REGION_HPP
