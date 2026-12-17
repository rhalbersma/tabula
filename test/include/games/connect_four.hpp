//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_CONNECT_FOUR_HPP
#define GAMES_CONNECT_FOUR_HPP

#include <tabula/board.hpp>           // board
#include <tabula/compass.hpp>         // compass_points
#include <tabula/dihedral.hpp>        // dihedral
#include <tabula/embedding.hpp>       // embedding
#include <tabula/game/game.hpp>       // game
#include <tabula/game/transition.hpp> // transition
#include <tabula/labels/labels.hpp>   // labels
#include <tabula/origin.hpp>          // origin
#include <tabula/padded.hpp>          // padded
#include <tabula/played.hpp>          // played
#include <tabula/ray.hpp>             // rays
#include <tabula/rect.hpp>            // rect
#include <tabula/region.hpp>          // region
#include <tabula/square.hpp>          // square
#include <algorithm>                  // all_of, count_if
#include <array>                      // array
#include <compare>                    // strong_ordering
#include <cstddef>                    // size_t
#include <cstdint>                    // uint8_t
#include <ranges>                     // iota
#include <vector>                     // vector

namespace games::connect_four {

using tabula::rect;

// Connect Four plays every square and counts and names them algebraically, as its discs stack from the bottom.
struct board
{
        tabula::region region;
        tabula::played played = tabula::played::all;
        tabula::origin origin = tabula::origin::bottom_left;
        tabula::labels labels = tabula::labels::algebraic;

        [[nodiscard]] friend auto operator==(board const&, board const&) -> bool = default;
};

static_assert(tabula::board<board>);

inline constexpr auto standard = board{rect(7, 6)};

// John Tromp's Fhourstones bitboard: column by column from a1, a sentinel above each, so a drop adds one to its column.
inline constexpr auto embedded_7x7 = tabula::embedding(standard.region, standard.played, tabula::padded{.right = 1}, tabula::dihedral::mirror_diagonal);

static_assert(embedded_7x7.width() == 7 and embedded_7x7.height() == 7 and embedded_7x7.size() == 49);

// The side that dropped a disc, or none on an empty place.
enum class player : std::uint8_t
{
        none,
        first,
        second,
};

[[nodiscard]] constexpr auto opponent(player p) noexcept
        -> player
{
        return p == player::first ? player::second : player::first;
}

inline constexpr auto files  = 7;
inline constexpr auto ranks  = 6;
inline constexpr auto in_row = 4;

// The discs on the embedding's places, each file's height, the side to move, and whether play ended in a line.
struct state
{
        std::array<player, embedded_7x7.size()> discs{};
        std::array<int, files> heights{};
        player side       = player::first;
        bool line_of_four = false;

        [[nodiscard]] friend auto operator==(state const&, state const&) -> bool                  = default;
        [[nodiscard]] friend auto operator<=>(state const&, state const&) -> std::strong_ordering = default;

        [[nodiscard]] constexpr auto to_move() const noexcept
                -> player
        {
                return side;
        }
};

// Whether the disc on a place completes a line of four of its side's discs, walked along the rays through it.
[[nodiscard]] constexpr auto completes_line(state const& s, std::size_t place)
        -> bool
{
        auto const owner         = s.discs[place];
        constexpr auto half_turn = tabula::compass_points / 2;
        for (auto const d : std::views::iota(0UZ, half_turn)) {
                auto length = 1;
                for (auto const direction : {d, d + half_turn}) {
                        for (auto const next : tabula::rays<embedded_7x7>[direction][place]) {
                                if (s.discs[next] != owner) {
                                        break;
                                }
                                ++length;
                        }
                }
                if (length >= in_row) {
                        return true;
                }
        }
        return false;
}

// The rules: drop a disc on a file that is not full, and none once a line of four ends play.
struct transition
{
        using state_type  = state;
        using action_type = int;

        // The files that take a disc, from a to g.
        [[nodiscard]] constexpr auto generate(state const& s) const
                -> std::vector<int>
        {
                auto files_open = std::vector<int>();
                if (s.line_of_four) {
                        return files_open;
                }
                for (auto const file : std::views::iota(0, files)) {
                        if (s.heights[static_cast<std::size_t>(file)] < ranks) {
                                files_open.push_back(file);
                        }
                }
                return files_open;
        }

        [[nodiscard]] constexpr auto size(state const& s) const
                -> std::size_t
        {
                return s.line_of_four ? 0UZ : static_cast<std::size_t>(std::ranges::count_if(s.heights, [](int h) -> bool { return h < ranks; }));
        }

        [[nodiscard]] constexpr auto empty(state const& s) const
                -> bool
        {
                return s.line_of_four or std::ranges::all_of(s.heights, [](int h) -> bool { return h == ranks; });
        }

        [[nodiscard]] constexpr auto apply(state s, int file) const
                -> state
        {
                auto const place = embedded_7x7[tabula::square{.file = file, .rank = s.heights[static_cast<std::size_t>(file)]++}];
                s.discs[place]   = s.side;
                s.line_of_four   = completes_line(s, place);
                s.side           = opponent(s.side);
                return s;
        }
};

static_assert(tabula::transition<transition>);

// Connect Four: play starts on an empty board and ends in a line of four, which wins, or a full board, which draws.
struct game
{
        [[nodiscard]] constexpr auto transition() const noexcept
                -> connect_four::transition
        {
                return {};
        }

        [[nodiscard]] constexpr auto initial() const noexcept
                -> state
        {
                return {};
        }

        [[nodiscard]] constexpr auto is_terminal(state const& s) const
                -> bool
        {
                return connect_four::transition{}.empty(s);
        }

        // A line of four wins for the side that dropped its last disc, the one not to move; a full board is a draw.
        [[nodiscard]] constexpr auto utility(state const& s, player p) const noexcept
                -> int
        {
                if (not s.line_of_four) {
                        return 0;
                }
                return p == s.side ? -1 : +1;
        }
};

static_assert(tabula::game<game>);

} // namespace games::connect_four

#endif // GAMES_CONNECT_FOUR_HPP
