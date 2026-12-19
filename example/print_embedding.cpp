//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/chess.hpp>         // capablanca, embedded_10x12, embedded_15x12_33, embedded_15x12_34, embedded_15x15, embedded_16x12, embedded_16x16, embedded_16x8, embedded_8x8, grand, standard
#include <games/draughts.hpp>      // board, canadian, checkers, dumm, international, italian, ktar, mertens_add_k9, mertens_cut_j10, micro, nano, portuguese, spantsiretti, sri_lankan, turkish
#include <games/stratego.hpp>      // classic, l_attaque, quick_arena
#include <ludi/geom/board.hpp>     // board
#include <ludi/geom/embedding.hpp> // embedding
#include <ludi/geom/format.hpp>    // formatter
#include <ludi/geom/padded.hpp>    // padded
#include <ludi/geom/played.hpp>    // played
#include <ludi/geom/rect.hpp>      // rect
#include <array>                   // array
#include <print>                   // println
#include <string_view>             // string_view
#include <utility>                 // pair

using namespace games;

namespace {

constexpr auto odd = draughts::board{ludi::rect(10, 10), ludi::played::odd};

constexpr auto draughts_layouts = std::array{
        std::pair{draughts::nano, ludi::padded{.right = 1}}, std::pair{draughts::micro, ludi::padded{.right = 1}}, std::pair{draughts::checkers, ludi::padded{.right = 1}}, std::pair{draughts::italian, ludi::padded{.right = 1}}, std::pair{draughts::portuguese, ludi::padded{.right = 1}}, std::pair{draughts::international, ludi::padded{.right = 1}}, std::pair{draughts::international, ludi::padded{.right = 3}}, std::pair{draughts::canadian, ludi::padded{.right = 1}}, std::pair{draughts::sri_lankan, ludi::padded{.right = 1}}, std::pair{draughts::dumm, ludi::padded{.right = 1}}, std::pair{draughts::spantsiretti, ludi::padded{.right = 1}}, std::pair{draughts::ktar(10, 11), ludi::padded{.right = 1}}, std::pair{draughts::ktar(10, 12), ludi::padded{.right = 1}}, std::pair{draughts::board{ludi::rect(19, 10)}, ludi::padded{.right = 1}}, std::pair{odd, ludi::padded{.right = 9}}, std::pair{draughts::mertens_cut_j10, ludi::padded{.right = 1}}, std::pair{draughts::mertens_add_k9, ludi::padded{.right = 1}}, std::pair{draughts::turkish, ludi::padded{.right = 1}}, std::pair{odd, ludi::padded{.top = 1, .right = 1, .bottom = 1}}
};

constexpr auto stratego_layouts = std::array{
        std::pair{stratego::l_attaque, ludi::padded{.right = 1}}, std::pair{stratego::classic, ludi::padded{.right = 1}}, std::pair{stratego::quick_arena, ludi::padded{.right = 1}}
};

constexpr auto chess_layouts = std::array{
        std::pair{chess::standard, chess::embedded_8x8.padded}, std::pair{chess::standard, chess::embedded_10x12.padded}, std::pair{chess::standard, chess::embedded_15x12_33.padded}, std::pair{chess::standard, chess::embedded_15x12_34.padded}, std::pair{chess::standard, chess::embedded_15x15.padded}, std::pair{chess::standard, chess::embedded_16x8.padded}, std::pair{chess::standard, chess::embedded_16x12.padded}, std::pair{chess::standard, chess::embedded_16x16.padded}, std::pair{chess::capablanca, chess::embedded_10x12.padded}, std::pair{chess::grand, chess::embedded_10x12.padded}
};

[[nodiscard]] auto colour(ludi::played p) -> std::string_view
{
        return p == ludi::played::all ? "all" : p == ludi::played::even ? "even"
                                                                        : "odd";
}

// Formatted outside any generic lambda, which keeps Clang from leaving the format sinks' virtual members undefined.
auto print_layout(ludi::board auto const& b, ludi::padded pad) -> void
{
        auto const e = ludi::embedding(b, pad);
        std::println("{}\n{}", b, e);
        std::println("board: W = {}, H = {}, played = {}", b.region.bounding_rect().width(), b.region.bounding_rect().height(), colour(b.played));
        std::println("embedding: W = {}, H = {}, played = {}, size = {} ({})", e.width(), e.height(), colour(e.played), e.size(), e.valid_size());
        std::println("directional strides: {}", e.strides());
        std::println("{:->40}", "");
}

} // namespace

auto main() -> int
{
        for (auto const& [b, pad] : draughts_layouts) {
                print_layout(b, pad);
        }
        for (auto const& [b, pad] : stratego_layouts) {
                print_layout(b, pad);
        }
        for (auto const& [b, pad] : chess_layouts) {
                print_layout(b, pad);
        }
}
