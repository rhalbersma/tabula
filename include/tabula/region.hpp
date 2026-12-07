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

// A square named by its number in numeric notation, such as 32, or in algebraic notation, such as "c5".
struct square_id
{
        int file   = -1;
        int rank   = -1;
        int number = 0;

        constexpr square_id() = default;

        // NOLINTNEXTLINE(misc-explicit-constructor): rect{10, 10} - 32 cuts a square by number
        constexpr square_id(int n)
                : number(n)
        {
                if (n < 1) {
                        throw std::invalid_argument("a square's number counts from 1");
                }
        }

        template<std::size_t N>
        // NOLINTNEXTLINE(misc-explicit-constructor, modernize-avoid-c-arrays): rect{10, 10} - "c5" cuts a square by name
        constexpr square_id(char const (&name)[N])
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

        // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): file before rank, as algebraic notation names a square
        [[nodiscard]] static constexpr auto at(int file, int rank) noexcept
                -> square_id
        {
                auto id = square_id();
                id.file = file;
                id.rank = rank;
                return id;
        }

        [[nodiscard]] friend constexpr auto operator==(square_id const&, square_id const&) noexcept -> bool = default;

        [[nodiscard]] constexpr auto is_numbered() const noexcept
        {
                return number != 0;
        }

        [[nodiscard]] constexpr auto is_named() const noexcept
        {
                return file >= 0;
        }
};

// A block of squares from its lower-left to its upper-right corner, both included.
struct rect
{
        square_id lower_left;
        square_id upper_right;
        bool is_size = false;

        constexpr rect() = default;

        // The width comes first: rect{10, 8} is ten files by eight ranks, from a1.
        constexpr rect(int width, int height) noexcept
                : lower_left(square_id::at(0, 0))
                , upper_right(square_id::at(width - 1, height - 1))
                , is_size(true)
        {}

        template<std::size_t N, std::size_t M>
        // NOLINTNEXTLINE(modernize-avoid-c-arrays): rect{"c5", "d6"} spells a block by its corners
        constexpr rect(char const (&lower_left_name)[N], char const (&upper_right_name)[M])
                : lower_left(lower_left_name)
                , upper_right(upper_right_name)
        {}

        [[nodiscard]] friend constexpr auto operator==(rect const&, rect const&) noexcept -> bool = default;

        [[nodiscard]] constexpr auto is_ordered() const noexcept
        {
                return lower_left.file <= upper_right.file and lower_left.rank <= upper_right.rank;
        }

        [[nodiscard]] constexpr auto contains(int file, int rank) const noexcept
        {
                return lower_left.file <= file and file <= upper_right.file and lower_left.rank <= rank and rank <= upper_right.rank;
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

// One rect or one square, added to a region or cut from it.
struct region_term
{
        bool is_added  = true;
        bool is_square = false;
        rect area;
        square_id square;

        [[nodiscard]] friend constexpr auto operator==(region_term const&, region_term const&) noexcept -> bool = default;

        [[nodiscard]] constexpr auto contains(int file, int rank, int number) const noexcept
        {
                if (not is_square) {
                        return area.contains(file, rank);
                }
                return square.is_numbered() ? number == square.number : file == square.file and rank == square.rank;
        }
};

// The squares of a board: the union of the added terms less the union of the cut ones, whatever their order.
struct region
{
        static constexpr auto capacity = 8UZ;

        std::array<region_term, capacity> terms{};
        std::size_t size = 0;

        tabula::coloring coloring = tabula::coloring::none;

        constexpr region() = default;

        // NOLINTNEXTLINE(misc-explicit-constructor): board{.region = rect{8, 8}} spells a board by its one block
        constexpr region(rect area)
        {
                push(true, area);
        }

        // NOLINTNEXTLINE(misc-explicit-constructor): board{.region = cheq{10, 10}} spells a board by its one block
        constexpr region(cheq block)
                : coloring(block.coloring)
        {
                push(true, block.area);
        }

        [[nodiscard]] friend constexpr auto operator==(region const&, region const&) noexcept -> bool = default;

        constexpr auto push(bool is_added, rect area)
                -> void
        {
                push({.is_added = is_added, .is_square = false, .area = area, .square = {}});
        }

        constexpr auto push(bool is_added, square_id square)
                -> void
        {
                push({.is_added = is_added, .is_square = true, .area = {}, .square = square});
        }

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
                                files = std::max(files, 1 + (term.is_square ? term.square.file : term.area.upper_right.file));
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
                                ranks = std::max(ranks, 1 + (term.is_square ? term.square.rank : term.area.upper_right.rank));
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
                auto const numbered = [](region_term const& term) -> bool { return term.is_square and term.square.is_numbered(); };
                auto const named    = [=](region_term const& term) -> bool { return not numbered(term); };
                auto low_file       = 0;
                auto low_rank       = 0;
                auto any_added      = false;
                for (auto const& term : terms_used) {
                        // A size such as rect{4, 2} is a block from a1, which a cut would read as squares 4 and 2.
                        if (not term.is_square and (not term.area.is_ordered() or (term.area.is_size and not term.is_added))) {
                                return false;
                        }
                        if (term.is_added) {
                                if (numbered(term)) {
                                        return false;
                                }
                                auto const corner = term.is_square ? term.square : term.area.lower_left;
                                low_file          = any_added ? std::min(low_file, corner.file) : corner.file;
                                low_rank          = any_added ? std::min(low_rank, corner.rank) : corner.rank;
                                any_added         = true;
                        }
                }
                return any_added and low_file == 0 and low_rank == 0 and (cuts(numbered) or cuts(named));
        }

        // Whether each named square is playable on the grid, each number within its size and each rect within its bounds.
        [[nodiscard]] constexpr auto is_on(auto grid) const noexcept
        {
                auto const in_bounds = [=](square_id corner) -> bool {
                        return 0 <= corner.file and corner.file < grid.width and 0 <= corner.rank and corner.rank < grid.height;
                };
                return std::ranges::all_of(used(), [=](region_term const& term) -> bool {
                        if (not term.is_square) {
                                return in_bounds(term.area.lower_left) and in_bounds(term.area.upper_right);
                        }
                        return term.square.is_numbered() ? term.square.number <= grid.size() : grid.is_valid(std::pair{term.square.file, term.square.rank});
                });
        }

private:
        constexpr auto push(region_term term)
                -> void
        {
                if (size == capacity) {
                        throw std::length_error("a region holds at most eight terms");
                }
                terms[size++] = term;
        }
};

[[nodiscard]] constexpr auto operator+(region lhs, rect rhs)
        -> region
{
        lhs.push(true, rhs);
        return lhs;
}

[[nodiscard]] constexpr auto operator+(region lhs, square_id rhs)
        -> region
{
        lhs.push(true, rhs);
        return lhs;
}

[[nodiscard]] constexpr auto operator-(region lhs, rect rhs)
        -> region
{
        lhs.push(false, rhs);
        return lhs;
}

[[nodiscard]] constexpr auto operator-(region lhs, square_id rhs)
        -> region
{
        lhs.push(false, rhs);
        return lhs;
}

} // namespace tabula

#endif // TABULA_REGION_HPP
