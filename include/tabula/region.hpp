//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_REGION_HPP
#define TABULA_REGION_HPP

#include <algorithm>    // all_of, any_of, max, min
#include <array>        // array
#include <charconv>     // from_chars
#include <cstddef>      // size_t
#include <cstdint>      // int8_t
#include <span>         // span
#include <stdexcept>    // invalid_argument, length_error
#include <system_error> // errc
#include <utility>      // pair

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

// A block from a1 whose playable squares are one colour of a chequer.
struct cheq
{
        rect area;
        tabula::coloring coloring = tabula::coloring::odd;

        // The width comes first, as for a rect, and a1 is playable unless the coloring is even.
        constexpr cheq(int width, int height, tabula::coloring c = tabula::coloring::odd)
                : area(width, height)
                , coloring(c)
        {
                if (c == tabula::coloring::none) {
                        throw std::invalid_argument("a chequered block is coloured even or odd: an uncoloured one is a rect");
                }
        }

        [[nodiscard]] friend constexpr auto operator==(cheq const&, cheq const&) noexcept -> bool = default;
};

// One rect added to a region or cut from it, or one square cut by its number, which the board's origin resolves.
struct region_term
{
        bool is_added = true;
        rect area;
        int number = 0;

        [[nodiscard]] friend constexpr auto operator==(region_term const&, region_term const&) noexcept -> bool = default;

        [[nodiscard]] constexpr auto is_numbered() const noexcept
        {
                return number != 0;
        }

        [[nodiscard]] constexpr auto contains(int file, int rank, int square_number) const noexcept
        {
                return is_numbered() ? square_number == number : area.contains(file, rank);
        }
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

        constexpr region() = default;

        // NOLINTNEXTLINE(misc-explicit-constructor): board{.region = rect{8, 8}} spells a board by its one block
        constexpr region(rect area)
        {
                push({.is_added = true, .area = area, .number = 0});
        }

        // NOLINTNEXTLINE(misc-explicit-constructor): board{.region = cheq{10, 10}} spells a board by its one block
        constexpr region(cheq block)
                : coloring(block.coloring)
        {
                push({.is_added = true, .area = block.area, .number = 0});
        }

        [[nodiscard]] friend constexpr auto operator==(region const&, region const&) noexcept -> bool = default;

        [[nodiscard]] constexpr auto used() const noexcept
        {
                return std::span(terms.data(), size);
        }

        // Whether a square of the bounding box, given by its coordinates and its number, belongs to the region.
        [[nodiscard]] constexpr auto contains(int file, int rank, int number) const noexcept
        {
                auto const covers = [=](region_term const& term) -> bool {
                        return term.contains(file, rank, number);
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

        // Whether the terms make sense on their own, before a grid gives them their place.
        [[nodiscard]] constexpr auto is_well_formed() const noexcept
        {
                auto const terms_used = used();
                auto const cuts       = [=](auto pred) -> bool {
                        return std::ranges::all_of(terms_used, [=](region_term const& term) -> bool { return term.is_added or pred(term); });
                };
                auto const numbered = [](region_term const& term) -> bool { return term.is_numbered(); };
                auto const named    = [](region_term const& term) -> bool { return not term.is_numbered(); };
                auto low_file       = 0;
                auto low_rank       = 0;
                auto any_added      = false;
                for (auto const& term : terms_used) {
                        if (not term.is_numbered() and not term.area.is_ordered()) {
                                return false;
                        }
                        if (term.is_added) {
                                low_file  = any_added ? std::min(low_file, term.area.lower_left.file) : term.area.lower_left.file;
                                low_rank  = any_added ? std::min(low_rank, term.area.lower_left.rank) : term.area.lower_left.rank;
                                any_added = true;
                        }
                }
                return any_added and low_file == 0 and low_rank == 0 and (cuts(numbered) or cuts(named));
        }

        // Whether each named square is playable, each number within the grid's size and each rect within its bounds.
        [[nodiscard]] constexpr auto is_on(auto grid) const noexcept
        {
                auto const in_bounds = [=](coordinates corner) -> bool {
                        return 0 <= corner.file and corner.file < grid.width and 0 <= corner.rank and corner.rank < grid.height;
                };
                return std::ranges::all_of(used(), [=](region_term const& term) -> bool {
                        if (term.is_numbered()) {
                                return term.number <= grid.size();
                        }
                        auto const corner = term.area.lower_left;
                        return in_bounds(corner) and in_bounds(term.area.upper_right) and (not term.area.is_square() or grid.is_valid(std::pair{corner.file, corner.rank}));
                });
        }

private:
        friend constexpr auto operator+(region lhs, rect rhs) -> region;
        friend constexpr auto operator-(region lhs, rect rhs) -> region;
        friend constexpr auto operator-(region lhs, int number) -> region;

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
        lhs.push({.is_added = true, .area = rhs, .number = 0});
        return lhs;
}

[[nodiscard]] constexpr auto operator-(region lhs, rect rhs)
        -> region
{
        lhs.push({.is_added = false, .area = rhs, .number = 0});
        return lhs;
}

// A number counts the squares of the board from its origin, which only the board knows.
[[nodiscard]] constexpr auto operator-(region lhs, int number)
        -> region
{
        if (number < 1) {
                throw std::invalid_argument("a square's number counts from 1");
        }
        lhs.push({.is_added = false, .area = {}, .number = number});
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
