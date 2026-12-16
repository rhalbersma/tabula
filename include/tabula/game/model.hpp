//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_GAME_MODEL_HPP
#define TABULA_GAME_MODEL_HPP

#include <concepts> // convertible_to, copyable, equality_comparable, regular, same_as, totally_ordered
#include <cstddef>  // size_t
#include <ranges>   // empty, range_value_t, size, sized_range
#include <utility>  // declval

namespace tabula {

// What the rules read to list and apply actions, copied and compared; no empty default, as a rule sets the start.
template<class S>
concept state = std::copyable<S> and std::equality_comparable<S>;

// A move as the rules list it, copied and compared, and meaningful in the state it was listed in.
template<class A>
concept action = std::copyable<A> and std::equality_comparable<A>;

// The type of the actions a model lists in a state.
template<class Model, class State>
using model_action_t = std::ranges::range_value_t<decltype(std::declval<Model const&>().actions(std::declval<State const&>()))>;

// A deterministic transition model: the actions legal in a state, and the state each of them leads to.
template<class Model, class State>
concept transition_model = state<State> and requires (Model const& m, State const& s) {
        { m.actions(s) } -> std::ranges::sized_range;
} and action<model_action_t<Model, State>> and requires (Model const& m, State const& s, model_action_t<Model, State> const& a) {
        { m.result(s, a) } -> std::same_as<State>;
};

// How many actions a model lists in a state, by the model's own count where it has one.
template<class Model, class State>
        requires transition_model<Model, State>
[[nodiscard]] constexpr auto count(Model const& m, State const& s)
        -> std::size_t
{
        if constexpr (requires { { m.count(s) } -> std::convertible_to<std::size_t>; }) {
                return m.count(s);
        } else {
                return static_cast<std::size_t>(std::ranges::size(m.actions(s)));
        }
}

// Whether a model lists any action in a state, by the model's own test where it has one.
template<class Model, class State>
        requires transition_model<Model, State>
[[nodiscard]] constexpr auto detect(Model const& m, State const& s)
        -> bool
{
        if constexpr (requires { { m.detect(s) } -> std::same_as<bool>; }) {
                return m.detect(s);
        } else {
                return not std::ranges::empty(m.actions(s));
        }
}

// A transition model of a game between players: whose turn it is, where play ends, and what the end is worth to each.
template<class Game, class State>
concept game = transition_model<Game, State> and requires (Game const& g, State const& s) {
        { g.to_move(s) } -> std::regular;
        { g.is_terminal(s) } -> std::same_as<bool>;
        { g.utility(s, g.to_move(s)) } -> std::totally_ordered;
};

} // namespace tabula

#endif // TABULA_GAME_MODEL_HPP
