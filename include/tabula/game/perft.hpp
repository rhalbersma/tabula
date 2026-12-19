//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_GAME_PERFT_HPP
#define TABULA_GAME_PERFT_HPP

#include <tabula/game/detail/transition.hpp> // transition, transition_action_t
#include <cstddef>                           // size_t
#include <utility>                           // pair
#include <vector>                            // vector

namespace tabula {

// The number of action sequences of exactly a given length from a state, counted by a depth-limited tree search.
template<transition T>
// NOLINTNEXTLINE(misc-no-recursion): a depth-limited tree search recurses once per ply, to a depth the caller bounds
[[nodiscard]] constexpr auto perft(T const& t, transition_state_t<T> const& s, std::size_t depth)
        -> std::size_t
{
        if (depth == 0) {
                return 1;
        }
        if (depth == 1) {
                return t.size(s);
        }
        auto leaves = 0UZ;
        for (auto const& a : t.generate(s)) {
                leaves += perft(t, t.apply(s, a), depth - 1);
        }
        return leaves;
}

// Each action in a state, in the order the transition generates them, with the perft one shorter from where it leads.
template<transition T>
[[nodiscard]] constexpr auto divide(T const& t, transition_state_t<T> const& s, std::size_t depth)
        -> std::vector<std::pair<transition_action_t<T>, std::size_t>>
{
        auto subtotals = std::vector<std::pair<transition_action_t<T>, std::size_t>>();
        if (depth == 0) {
                return subtotals;
        }
        for (auto const& a : t.generate(s)) {
                subtotals.emplace_back(a, perft(t, t.apply(s, a), depth - 1));
        }
        return subtotals;
}

} // namespace tabula

#endif // TABULA_GAME_PERFT_HPP
