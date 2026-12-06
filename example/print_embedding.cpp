//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <tabula/board.hpp>    // basic_board, board, no_parity
#include <tabula/dihedral.hpp> // dihedral
#include <tabula/format.hpp>   // formatter
#include <tabula/padding.hpp>  // padding, pad_boxed, pad_right
#include <tabula/region.hpp>   // rect, region
#include <tabula/tuple.hpp>    // for_each
#include <print>               // print, println
#include <tuple>               // tuple

namespace {

using namespace tabula;

// Draughts numbers its squares from the top left, so its origin flips the board.
constexpr auto draughts(region r, int parity = 1, padding p = pad_right(1))
        -> board
{
        return {.region = r, .parity = parity, .padding = p, .origin = dihedral::mirror_vertical};
}

constexpr auto plain(region r, padding p = {})
        -> board
{
        return {.region = r, .parity = no_parity, .padding = p, .origin = dihedral::identity};
}

} // namespace

auto main() -> int
{
        constexpr auto boards = std::tuple{
                // draughts
                basic_board<draughts(rect(4, 4))>{}, basic_board<draughts(rect(6, 6))>{}, basic_board<draughts(rect(8, 8))>{}, basic_board<draughts(rect(8, 8), 0)>{}, basic_board<draughts(rect(10, 10))>{}, basic_board<draughts(rect(10, 10), 1, pad_right(2))>{}, basic_board<draughts(rect(12, 12))>{}, basic_board<draughts(rect(12, 12), 0)>{}, basic_board<draughts(rect(14, 14))>{}, basic_board<draughts(rect(10, 8))>{}, basic_board<draughts(rect(10, 11), 0)>{}, basic_board<draughts(rect(10, 12), 0)>{}, basic_board<draughts(rect(19, 10))>{}, basic_board<draughts(rect(10, 10), 0, pad_right(9))>{}, basic_board<draughts(rect(10, 10) - 5)>{}, basic_board<draughts(rect(10, 10) + "k9")>{}, basic_board<plain(rect(8, 8), pad_right(1))>{}, basic_board<draughts(rect(10, 10), 0, padding{1, 1, 1, 0})>{},
                // stratego
                basic_board<plain(rect(9, 10) - rect("c5", "c6") - rect("e5", "e6") - rect("g5", "g6"), pad_right(1))>{}, basic_board<plain(rect(10, 10) - rect("c5", "d6") - rect("g5", "h6"), pad_right(1))>{}, basic_board<plain(rect(8, 8) - rect("c4", "c5") - rect("f4", "f5"), pad_right(1))>{},
                // chess
                basic_board<plain(rect(8, 8))>{}, basic_board<plain(rect(8, 8), pad_boxed(2, 1))>{}, basic_board<plain(rect(8, 8), padding{.top = 2, .right = 4, .bottom = 2, .left = 3})>{}, basic_board<plain(rect(8, 8), padding{.top = 2, .right = 3, .bottom = 2, .left = 4})>{}, basic_board<plain(rect(8, 8), padding{.top = 4, .right = 4, .bottom = 3, .left = 3})>{}, basic_board<plain(rect(8, 8), pad_right(8))>{}, basic_board<plain(rect(8, 8), pad_boxed(2, 4))>{}, basic_board<plain(rect(8, 8), pad_boxed(4, 4))>{}, basic_board<plain(rect(10, 8), pad_boxed(2, 1))>{}, basic_board<plain(rect(10, 10), pad_boxed(2, 1))>{}
        };

        for_each(boards, [](auto b) {
                std::println("{}\n", b);
                std::print("config: W = {}, H = {}", b.width, b.height);
                if constexpr (b.is_chequered) {
                        std::print(", P = {}", b.parity());
                }
                std::println(", size = {}", b.size);
                std::print("padded: W = {}, H = {}", b.padded_width, b.padded_height);
                if constexpr (b.is_chequered) {
                        std::print(", P = {}", b.padded_parity());
                }
                std::println(", size = {} ({})", b.padded_size, b.valid_size);
                std::println("directional strides: {}", b.strides);
                std::println("{:->40}", "");
        });
}
