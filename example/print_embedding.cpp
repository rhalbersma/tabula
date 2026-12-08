//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/chess.hpp>      // capablanca, embedded_10x12, embedded_15x12_33, embedded_15x12_34, embedded_15x15, embedded_16x12, embedded_16x16, embedded_16x8, embedded_8x8, grand, standard
#include <games/draughts.hpp>   // board, canadian, checkers, dumm, embedded_13x10, international, italian, ktar, mertens_add_k9, mertens_cut_j10, micro, nano, padding, portuguese, spantsiretti, sri_lankan, turkish
#include <games/stratego.hpp>   // classic, l_attaque, padding, quick_arena
#include <tabula/embedding.hpp> // embedding
#include <tabula/format.hpp>    // formatter
#include <tabula/padded.hpp>    // padded
#include <tabula/played.hpp>    // played
#include <tabula/rect.hpp>      // rect
#include <tabula/tuple.hpp>     // for_each
#include <print>                // print, println
#include <string_view>          // string_view
#include <tuple>                // tuple
#include <utility>              // pair

using namespace games;

namespace {

// Formatted outside the generic lambda, the strides keep Clang 22 from leaving a padding sink undefined.
auto print_strides(tabula::embedding const& e) -> void
{
        std::println("directional strides: {}", e.strides());
}

} // namespace

auto main() -> int
{
        constexpr auto odd     = draughts::board{tabula::rect(10, 10), tabula::played::odd};
        constexpr auto layouts = std::tuple{
                // draughts
                std::pair{draughts::nano, draughts::padding}, std::pair{draughts::micro, draughts::padding}, std::pair{draughts::checkers, draughts::padding}, std::pair{draughts::italian, draughts::padding}, std::pair{draughts::portuguese, draughts::padding}, std::pair{draughts::international, draughts::padding}, std::pair{draughts::international, draughts::embedded_13x10.padded}, std::pair{draughts::canadian, draughts::padding}, std::pair{draughts::sri_lankan, draughts::padding}, std::pair{draughts::dumm, draughts::padding}, std::pair{draughts::spantsiretti, draughts::padding}, std::pair{draughts::ktar(10, 11), draughts::padding}, std::pair{draughts::ktar(10, 12), draughts::padding}, std::pair{draughts::board{tabula::rect(19, 10)}, draughts::padding}, std::pair{odd, tabula::padded{.right = 9}}, std::pair{draughts::mertens_cut_j10, draughts::padding}, std::pair{draughts::mertens_add_k9, draughts::padding}, std::pair{draughts::turkish, draughts::padding}, std::pair{odd, tabula::padded{.top = 1, .right = 1, .bottom = 1}},
                // stratego
                std::pair{stratego::l_attaque, stratego::padding}, std::pair{stratego::classic, stratego::padding}, std::pair{stratego::quick_arena, stratego::padding},
                // chess
                std::pair{chess::standard, chess::embedded_8x8.padded}, std::pair{chess::standard, chess::embedded_10x12.padded}, std::pair{chess::standard, chess::embedded_15x12_33.padded}, std::pair{chess::standard, chess::embedded_15x12_34.padded}, std::pair{chess::standard, chess::embedded_15x15.padded}, std::pair{chess::standard, chess::embedded_16x8.padded}, std::pair{chess::standard, chess::embedded_16x12.padded}, std::pair{chess::standard, chess::embedded_16x16.padded}, std::pair{chess::capablanca, chess::embedded_10x12.padded}, std::pair{chess::grand, chess::embedded_10x12.padded}
        };

        auto const colour = [](tabula::played p) -> std::string_view { return p == tabula::played::all ? "all" : p == tabula::played::even ? "even"
                                                                                                                                           : "odd"; };

        tabula::for_each(layouts, [&](auto const& layout) -> void {
                auto const& [b, pad] = layout;
                auto const e         = tabula::embedding(b, pad);
                std::println("{}\n{}", b, e);
                std::println("board: W = {}, H = {}, played = {}", b.region.bounding_rect().width(), b.region.bounding_rect().height(), colour(b.played));
                std::println("embedding: W = {}, H = {}, played = {}, size = {} ({})", e.width(), e.height(), colour(e.played), e.size(), e.valid_size());
                print_strides(e);
                std::println("{:->40}", "");
        });
}
