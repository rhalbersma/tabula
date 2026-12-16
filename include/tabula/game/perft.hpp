//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_GAME_PERFT_HPP
#define TABULA_GAME_PERFT_HPP

#include <tabula/game/model.hpp> // count, model_action_t, transition_model
#include <cstddef>               // size_t
#include <utility>               // pair
#include <vector>                // vector

namespace tabula {

// The number of action sequences of exactly a given length from a state, counted by a depth-limited tree search.
template<class Model, class State>
        requires transition_model<Model, State>
// NOLINTNEXTLINE(misc-no-recursion): a depth-limited tree search recurses once per ply, to a depth the caller bounds
[[nodiscard]] constexpr auto perft(Model const& m, State const& s, std::size_t depth)
        -> std::size_t
{
        if (depth == 0) {
                return 1;
        }
        if (depth == 1) {
                return count(m, s);
        }
        auto leaves = 0UZ;
        for (auto const& a : m.actions(s)) {
                leaves += perft(m, m.result(s, a), depth - 1);
        }
        return leaves;
}

// Each action in a state, in the order the model lists them, with the perft one shorter from the state it leads to.
template<class Model, class State>
        requires transition_model<Model, State>
[[nodiscard]] constexpr auto divide(Model const& m, State const& s, std::size_t depth)
        -> std::vector<std::pair<model_action_t<Model, State>, std::size_t>>
{
        auto subtotals = std::vector<std::pair<model_action_t<Model, State>, std::size_t>>();
        if (depth == 0) {
                return subtotals;
        }
        for (auto const& a : m.actions(s)) {
                subtotals.emplace_back(a, perft(m, m.result(s, a), depth - 1));
        }
        return subtotals;
}

} // namespace tabula

#endif // TABULA_GAME_PERFT_HPP
