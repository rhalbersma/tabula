//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_REGION_HPP
#define LUDI_GEOM_DETAIL_REGION_HPP

#include <ludi/geom/detail/align_up.hpp> // align_up
#include <ludi/geom/detail/dihedral.hpp> // apply, dihedral
#include <ludi/geom/detail/expr.hpp>     // expr
#include <ludi/geom/detail/oper.hpp>     // oper
#include <ludi/geom/detail/rect.hpp>     // rect
#include <ludi/geom/detail/square.hpp>   // square
#include <ludi/geom/detail/term.hpp>     // term
#include <algorithm>                     // max, min
#include <array>                         // array
#include <bit>                           // countr_zero, popcount
#include <cstddef>                       // size_t
#include <cstdint>                       // uint64_t
#include <limits>                        // numeric_limits
#include <ranges>                        // iota
#include <span>                          // span
#include <stdexcept>                     // invalid_argument, length_error

namespace ludi {

// The squares of a board: its tight bounding rect from a1, and one bit per square of it, rank by rank.
struct region
{
        static constexpr auto word_bits = static_cast<std::size_t>(std::numeric_limits<std::uint64_t>::digits);

        // The largest board a region holds: 36 by 36, the board of taikyoku shogi.
        static constexpr auto max_area = 36UZ * 36UZ;

        static constexpr auto capacity = detail::align_up(max_area, word_bits);

        ludi::rect bounds;
        std::array<std::uint64_t, capacity / word_bits> bits = {};

        region() = default;

        // NOLINTNEXTLINE(google-explicit-constructor, hicpp-explicit-conversions, misc-explicit-constructor): a block is a region
        constexpr region(rect block)
                : region(evaluate(region(), std::array{detail::term{.rect = block, .oper = detail::oper::add}}))
        {}

        // NOLINTNEXTLINE(google-explicit-constructor, hicpp-explicit-conversions, misc-explicit-constructor): a game writes its region as an expression
        constexpr region(detail::expr const& e)
                : region(evaluate(region(), e.terms))
        {}

        [[nodiscard]] friend auto operator==(region const&, region const&) -> bool = default;

        [[nodiscard]] constexpr auto bounding_rect() const noexcept
                -> rect
        {
                return bounds;
        }

        [[nodiscard]] constexpr auto contains(square sq) const noexcept
                -> bool
        {
                return bounds.contains(sq) and test(bounds.index(sq));
        }

        [[nodiscard]] constexpr auto size() const noexcept
                -> std::size_t
        {
                auto count = 0UZ;
                for (auto const word : bits) {
                        count += static_cast<std::size_t>(std::popcount(word));
                }
                return count;
        }

        // The squares of the region before this one, rank by rank from the bottom left.
        [[nodiscard]] constexpr auto index(square sq) const noexcept
                -> std::size_t
        {
                auto const position = bounds.index(sq);
                auto count          = 0UZ;
                for (auto const w : std::views::iota(0UZ, position / word_bits)) {
                        count += static_cast<std::size_t>(std::popcount(bits[w]));
                }
                auto const below = (std::uint64_t{1} << (position % word_bits)) - 1;
                return count + static_cast<std::size_t>(std::popcount(bits[position / word_bits] & below));
        }

        // The region's square with n squares before it.
        [[nodiscard]] constexpr auto operator[](std::size_t n) const noexcept
                -> square
        {
                for (auto const w : std::views::iota(0UZ, bits.size())) {
                        auto word = bits[w];
                        for (; word != 0; word &= word - 1) {
                                if (n-- == 0) {
                                        return bounds[(w * word_bits) + static_cast<std::size_t>(std::countr_zero(word))];
                                }
                        }
                }
                return bounds.offset + bounds.extent;
        }

        // Cuts a block whose squares all belong to the region.
        [[nodiscard]] friend constexpr auto operator-(region lhs, rect rhs)
                -> region
        {
                return evaluate(lhs, std::array{detail::term{.rect = rhs, .oper = detail::oper::cut}});
        }

        // Adds a block none of whose squares belongs to the region.
        [[nodiscard]] friend constexpr auto operator+(region lhs, rect rhs)
                -> region
        {
                return evaluate(lhs, std::array{detail::term{.rect = rhs, .oper = detail::oper::add}});
        }

        // The image of the region, anchored at a1.
        [[nodiscard]] friend constexpr auto apply(dihedral d, region const& r) noexcept
                -> region
        {
                auto image   = region();
                image.bounds = apply(d, r.bounds);
                for (auto const n : std::views::iota(0UZ, r.bounds.size())) {
                        if (auto const sq = r.bounds[n]; r.test(n)) {
                                image.set(image.bounds.index(apply(d, r.bounds, sq)));
                        }
                }
                return image;
        }

private:
        [[nodiscard]] constexpr auto test(std::size_t position) const noexcept
                -> bool
        {
                return ((bits[position / word_bits] >> (position % word_bits)) & 1U) != 0;
        }

        constexpr auto set(std::size_t position) noexcept
                -> void
        {
                bits[position / word_bits] |= std::uint64_t{1} << (position % word_bits);
        }

        constexpr auto flip(std::size_t position) noexcept
                -> void
        {
                bits[position / word_bits] ^= std::uint64_t{1} << (position % word_bits);
        }

        // The base's bounds united with every added block: the grid the terms are applied on.
        [[nodiscard]] static constexpr auto frame_of(region const& base, std::span<detail::term const> terms)
                -> rect
        {
                auto frame = base.bounds;
                for (auto const& term : terms) {
                        if (term.rect.empty()) {
                                throw std::invalid_argument("a block holds at least one square");
                        }
                        if (term.oper == detail::oper::add) {
                                frame = frame.united(term.rect);
                        }
                }
                if (frame.empty()) {
                        throw std::invalid_argument("a region adds at least one block");
                }
                return frame;
        }

        // The frame's cells once the terms apply in order: an add must find its squares clear, a cut its squares set.
        [[nodiscard]] static constexpr auto cells_of(region const& base, std::span<detail::term const> terms, rect frame)
                -> region
        {
                if (frame.size() > capacity) {
                        throw std::length_error("a region's blocks span at most 1344 squares: 36 by 36, rounded up to whole words");
                }
                auto cells   = region();
                cells.bounds = frame;
                for (auto const n : std::views::iota(0UZ, base.bounds.size())) {
                        if (base.test(n)) {
                                cells.set(frame.index(base.bounds[n]));
                        }
                }
                for (auto const& term : terms) {
                        auto const is_added = term.oper == detail::oper::add;
                        for (auto const n : std::views::iota(0UZ, term.rect.size())) {
                                auto const s = term.rect[n];
                                if (not frame.contains(s) or cells.test(frame.index(s)) == is_added) {
                                        throw std::invalid_argument(is_added ? "an added block overlaps the region" : "a cut block reaches outside the region");
                                }
                                cells.flip(frame.index(s));
                        }
                }
                return cells;
        }

        // The smallest rect holding the cells that are set.
        [[nodiscard]] static constexpr auto tight_of(region const& cells)
                -> rect
        {
                auto first = square{.file = std::numeric_limits<int>::max(), .rank = std::numeric_limits<int>::max()};
                auto last  = square{.file = std::numeric_limits<int>::min(), .rank = std::numeric_limits<int>::min()};
                for (auto const n : std::views::iota(0UZ, cells.bounds.size())) {
                        if (cells.test(n)) {
                                auto const s = cells.bounds[n];
                                first        = {.file = std::min(first.file, s.file), .rank = std::min(first.rank, s.rank)};
                                last         = {.file = std::max(last.file, s.file), .rank = std::max(last.rank, s.rank)};
                        }
                }
                if (last.file < first.file) {
                        throw std::invalid_argument("a region keeps at least one square");
                }
                return {first, last};
        }

        // Applies the terms in order to the base, then shrinks the bounds to the squares that remain.
        [[nodiscard]] static constexpr auto evaluate(region const& base, std::span<detail::term const> terms)
                -> region
        {
                auto const cells = cells_of(base, terms, frame_of(base, terms));
                auto const tight = tight_of(cells);
                if (tight.offset != square{}) {
                        throw std::invalid_argument("a region's squares start at a1");
                }
                auto result   = region();
                result.bounds = tight;
                for (auto const n : std::views::iota(0UZ, cells.bounds.size())) {
                        if (cells.test(n)) {
                                result.set(tight.index(cells.bounds[n]));
                        }
                }
                return result;
        }
};

// The first two blocks of an expression, which converts to a region where a board holds one.
[[nodiscard]] constexpr auto operator-(rect lhs, rect rhs)
        -> detail::expr
{
        return detail::expr(lhs) - rhs;
}

[[nodiscard]] constexpr auto operator+(rect lhs, rect rhs)
        -> detail::expr
{
        return detail::expr(lhs) + rhs;
}

} // namespace ludi

#endif // LUDI_GEOM_DETAIL_REGION_HPP
