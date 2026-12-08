//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/chess.hpp>    // basic_board, board_08x08, board_10x12, board_15x12_33, board_15x12_34, board_15x15, board_16x08, board_16x12, board_16x16, capablanca, grand
#include <games/draughts.hpp> // basic_board, board, canadian, checkers, dumm, frisian, international, italian, ktar, mertens_add_k9, mertens_cut_5, micro, nano, portuguese, spantsiretti, sri_lankan, turkish
#include <games/stratego.hpp> // basic_board, classic, l_attaque, quick_arena
#include <tabula/board.hpp>   // basic_board
#include <tabula/format.hpp>  // formatter
#include <tabula/padding.hpp> // padding, pad_right
#include <tabula/region.hpp>  // cheq, coloring
#include <tabula/tuple.hpp>   // for_each
#include <print>              // print, println
#include <string_view>        // string_view
#include <tuple>              // tuple

using namespace games;

auto main() -> int
{
        constexpr auto boards = std::tuple{
                // draughts
                draughts::basic_board<draughts::nano>{}, draughts::basic_board<draughts::micro>{}, draughts::basic_board<draughts::checkers>{}, draughts::basic_board<draughts::italian>{}, draughts::basic_board<draughts::portuguese>{}, draughts::basic_board<draughts::international>{}, draughts::basic_board<draughts::frisian>{}, draughts::basic_board<draughts::canadian>{}, draughts::basic_board<draughts::sri_lankan>{}, draughts::basic_board<draughts::dumm>{}, draughts::basic_board<draughts::spantsiretti>{}, draughts::basic_board<draughts::ktar(10, 11)>{}, draughts::basic_board<draughts::ktar(10, 12)>{}, draughts::basic_board<draughts::board{.region = tabula::cheq(19, 10)}>{}, draughts::basic_board<draughts::board{.region = tabula::cheq(10, 10, tabula::coloring::even), .padding = tabula::pad_right(9)}>{}, draughts::basic_board<draughts::mertens_cut_5>{}, draughts::basic_board<draughts::mertens_add_k9>{}, tabula::basic_board<draughts::turkish>{}, draughts::basic_board<draughts::board{.region = tabula::cheq(10, 10, tabula::coloring::even), .padding = tabula::padding{1, 1, 1, 0}}>{},
                // stratego
                stratego::basic_board<stratego::l_attaque>{}, stratego::basic_board<stratego::classic>{}, stratego::basic_board<stratego::quick_arena>{},
                // chess
                chess::basic_board<chess::board_08x08>{}, chess::basic_board<chess::board_10x12>{}, chess::basic_board<chess::board_15x12_33>{}, chess::basic_board<chess::board_15x12_34>{}, chess::basic_board<chess::board_15x15>{}, chess::basic_board<chess::board_16x08>{}, chess::basic_board<chess::board_16x12>{}, chess::basic_board<chess::board_16x16>{}, chess::basic_board<chess::capablanca>{}, chess::basic_board<chess::grand>{}
        };

        auto const parity = [](tabula::coloring c) -> std::string_view { return c == tabula::coloring::odd ? "odd" : "even"; };

        for_each(boards, [&](auto b) {
                std::println("{}\n", b);
                std::print("config: W = {}, H = {}", b.width, b.height);
                if constexpr (b.is_chequered) {
                        std::print(", P = {}", parity(b.coloring));
                }
                std::println(", size = {}", b.size);
                std::print("padded: W = {}, H = {}", b.padded_width, b.padded_height);
                if constexpr (b.is_chequered) {
                        std::print(", P = {}", parity(b.padded_coloring));
                }
                std::println(", size = {} ({})", b.padded_size, b.valid_size);
                std::println("directional strides: {}", b.strides);
                std::println("{:->40}", "");
        });
}
