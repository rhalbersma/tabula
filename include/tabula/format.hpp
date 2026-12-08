//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_FORMAT_HPP
#define TABULA_FORMAT_HPP

#include <tabula/board.hpp>  // basic_board, board
#include <tabula/square.hpp> // basic_square
#include <format>            // format, format_error, format_to, formatter
#include <ranges>            // iota, reverse
#include <string>            // string, to_string

// A basic_board renders rank by rank from the top, each valid square as its bit or its name in a game's notation.
// Specializing std::formatter on a program-defined type is the only mechanism
// the standard offers for that, and [namespace.std]/2 expressly permits it.
template<tabula::board B>
// NOLINTNEXTLINE(bugprone-std-namespace-modification): permitted by [namespace.std]/2, see above
struct std::formatter<tabula::basic_board<B>>
{
        // n: the board's own notation, e: embedded bit, a: algebraic, d: draughts numbering, b: Battleship, s: shogi.
        char label = B.notation;

        constexpr auto parse(auto& ctx)
        {
                auto it = ctx.begin();
                if (it != ctx.end() and *it != '}') {
                        label = *it++;
                }
                if (label == 'n') {
                        label = B.notation;
                }
                if (label != 'e' and label != 'a' and label != 'd' and label != 'b' and label != 's') {
                        throw std::format_error("a basic_board's format spec is n, e, a, d, b or s");
                }
                if (label == 'd' and not tabula::basic_board<B>::is_chequered) {
                        throw std::format_error("draughts numbering counts the squares of a chequered board");
                }
                if ((label == 'b' or label == 's') and tabula::basic_board<B>::is_chequered) {
                        throw std::format_error("Battleship and shogi notation name the squares of a rectangular board");
                }
                if (it != ctx.end() and *it != '}') {
                        throw std::format_error("a basic_board's format spec is a single letter");
                }
                return it;
        }

        auto format(tabula::basic_board<B> const& board, auto& ctx) const
        {
                for (auto rank : std::views::iota(0, board.height) | std::views::reverse) {
                        for (auto file : std::views::iota(0, board.width)) {
                                if (auto const square = board.square(file, rank); board.is_valid(square)) {
                                        std::format_to(ctx.out(), "{:>4}", name(square));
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

private:
        using board_type = tabula::basic_board<B>;

        // The square's label in the notation that parse accepted for this board.
        [[nodiscard]] auto name(tabula::basic_square<board_type::grid> square) const
                -> std::string
        {
                if constexpr (board_type::is_chequered) {
                        if (label == 'd') {
                                return std::to_string(board_type::to_numeric(square));
                        }
                } else {
                        if (label == 'b') {
                                return board_type::to_battleship(square);
                        }
                        if (label == 's') {
                                return board_type::to_shogi(square);
                        }
                }
                return label == 'a' ? board_type::to_algebraic(square) : std::to_string(board_type::to_embedded(square));
        }
};

#endif // TABULA_FORMAT_HPP
