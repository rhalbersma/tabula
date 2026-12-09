//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_FORMAT_HPP
#define TABULA_FORMAT_HPP

#include <tabula/board.hpp>        // board, contains
#include <tabula/detail/label.hpp> // is_label_spec, label
#include <tabula/dihedral.hpp>     // apply
#include <tabula/embedding.hpp>    // embedding
#include <tabula/labelled.hpp>     // labelled
#include <tabula/square.hpp>       // square
#include <cstddef>                 // size_t
#include <format>                  // format_error, format_to, formatter
#include <ranges>                  // iota
#include <string>                  // to_string
#include <utility>                 // to_underlying
#include <vector>                  // vector

// A board renders rank by rank from the top, each square it plays on as its label.
// Specializing std::formatter on a program-defined type is the only mechanism
// the standard offers for that, and [namespace.std]/2 expressly permits it.
template<tabula::board B>
// NOLINTNEXTLINE(bugprone-std-namespace-modification): permitted by [namespace.std]/2, see above
struct std::formatter<B>
{
        // A letter of tabula::labels; none means the board's own labels.
        char spec = '\0';

        constexpr auto parse(auto& ctx)
        {
                auto it = ctx.begin();
                if (it != ctx.end() and *it != '}') {
                        spec = *it++;
                        if (not tabula::detail::is_label_spec(spec)) {
                                throw std::format_error("a board's format spec is a, b, d or s");
                        }
                }
                if (it != ctx.end() and *it != '}') {
                        throw std::format_error("a board's format spec is a single letter");
                }
                return it;
        }

        auto format(B const& board, auto& ctx) const
        {
                auto const letter = spec == '\0' ? std::to_underlying(board.labels) : spec;
                auto const bounds = board.region.bounding_rect();
                for (auto const rank : std::views::iota(bounds.offset.rank, bounds.offset.rank + bounds.height()) | std::views::reverse) {
                        for (auto const file : std::views::iota(bounds.offset.file, bounds.offset.file + bounds.width())) {
                                auto const sq = tabula::square{.file = file, .rank = rank};
                                std::format_to(ctx.out(), "{:>4}", contains(board, sq) ? tabula::detail::label(board, sq, letter) : "");
                        }
                        std::format_to(ctx.out(), "\n");
                }
                return ctx.out();
        }
};

// A square renders as its label on its board.
template<tabula::board B>
// NOLINTNEXTLINE(bugprone-std-namespace-modification): permitted by [namespace.std]/2, as for a board
struct std::formatter<tabula::labelled<B>>
{
        char spec = '\0';

        constexpr auto parse(auto& ctx)
        {
                auto it = ctx.begin();
                if (it != ctx.end() and *it != '}') {
                        spec = *it++;
                        if (not tabula::detail::is_label_spec(spec)) {
                                throw std::format_error("a labelled square's format spec is a, b, d or s");
                        }
                }
                if (it != ctx.end() and *it != '}') {
                        throw std::format_error("a labelled square's format spec is a single letter");
                }
                return it;
        }

        auto format(tabula::labelled<B> const& l, auto& ctx) const
        {
                return std::format_to(ctx.out(), "{}", tabula::detail::label(l.board, l.square, spec == '\0' ? std::to_underlying(l.board.labels) : spec));
        }
};

// An embedding renders rank by rank from the top in its own orientation, each square as its bit.
template<>
// NOLINTNEXTLINE(bugprone-std-namespace-modification): permitted by [namespace.std]/2, as for a board
struct std::formatter<tabula::embedding>
{
        constexpr auto parse(auto& ctx)
        {
                auto it = ctx.begin();
                if (it != ctx.end() and *it != '}') {
                        throw std::format_error("an embedding takes no format spec");
                }
                return it;
        }

        auto format(tabula::embedding const& e, auto& ctx) const
        {
                auto const bounds = e.region.bounding_rect();
                auto const placed = e.placed;
                auto cells        = std::vector<std::string>(placed.size());
                for (auto const n : std::views::iota(0UZ, bounds.size())) {
                        if (auto const sq = bounds[n]; e.contains(sq)) {
                                cells[placed.index(e.oriented(sq))] = std::to_string(e[sq]);
                        }
                }
                auto const width = static_cast<std::size_t>(placed.width());
                for (auto const rank : std::views::iota(0UZ, static_cast<std::size_t>(placed.height())) | std::views::reverse) {
                        for (auto const file : std::views::iota(0UZ, width)) {
                                std::format_to(ctx.out(), "{:>4}", cells[file + (rank * width)]);
                        }
                        std::format_to(ctx.out(), "\n");
                }
                return ctx.out();
        }
};

#endif // TABULA_FORMAT_HPP
