//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_FORMAT_HPP
#define TABULA_FORMAT_HPP

#include <tabula/board.hpp>   // basic_board
#include <tabula/padding.hpp> // padding
#include <format>             // format, format_error, format_to, formatter
#include <ranges>             // iota, reverse

// A basic_board renders rank by rank from the top, each valid square as its bit, notation number or algebraic name.
// Specializing std::formatter on a program-defined type is the only mechanism
// the standard offers for that, and [namespace.std]/2 expressly permits it.
template<auto Grid, class Lake, tabula::padding Padding, class Origin>
// NOLINTNEXTLINE(bugprone-std-namespace-modification): permitted by [namespace.std]/2, see above
struct std::formatter<tabula::basic_board<Grid, Lake, Padding, Origin>>
{
        // e: the embedding's bit, n: the numeric notation counted from the game's origin, a: the algebraic name.
        char label = 'e';

        constexpr auto parse(auto& ctx)
        {
                auto it = ctx.begin();
                if (it != ctx.end() and *it != '}') {
                        label = *it++;
                }
                if (label != 'e' and label != 'n' and label != 'a') {
                        throw std::format_error("a basic_board's format spec is e, n or a");
                }
                if (it != ctx.end() and *it != '}') {
                        throw std::format_error("a basic_board's format spec is a single letter");
                }
                return it;
        }

        auto format(tabula::basic_board<Grid, Lake, Padding, Origin> const& board, auto& ctx) const
        {
                for (auto rank : std::views::iota(0, board.height) | std::views::reverse) {
                        for (auto file : std::views::iota(0, board.width)) {
                                if (auto const square = board.square(file, rank); board.is_valid(square)) {
                                        switch (label) {
                                                case 'n':
                                                        std::format_to(ctx.out(), "{:>4}", board.sequential1(square));
                                                        break;
                                                case 'a':
                                                        std::format_to(ctx.out(), "{:>4}", std::format("{:c}{}", static_cast<char>('a' + file), rank + 1));
                                                        break;
                                                default:
                                                        std::format_to(ctx.out(), "{:>4}", board.embedded(square));
                                        }
                                } else {
                                        std::format_to(ctx.out(), "{:>4}", "");
                                }
                                if (file == board.width - 1) {
                                        std::format_to(ctx.out(), "\n");
                                }
                        }
                }
                return ctx.out();
        }
};

#endif // TABULA_FORMAT_HPP
