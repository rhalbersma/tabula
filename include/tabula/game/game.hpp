//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_GAME_GAME_HPP
#define TABULA_GAME_GAME_HPP

#include <tabula/game/detail/state.hpp>      // state_player_t
#include <tabula/game/detail/transition.hpp> // transition, transition_action_t, transition_state_t
#include <concepts>                          // same_as, totally_ordered
#include <type_traits>                       // remove_cvref_t
#include <utility>                           // declval

namespace tabula {

template<class G>
using game_transition_t = std::remove_cvref_t<decltype(std::declval<G const&>().transition())>;

template<class G>
using game_state_t = transition_state_t<game_transition_t<G>>;

template<class G>
using game_action_t = transition_action_t<game_transition_t<G>>;

template<class G>
using game_player_t = state_player_t<game_state_t<G>>;

// Two agents taking turns: the transition between states, where play starts and ends, and what the end is worth.
template<class G>
concept game = transition<game_transition_t<G>> and requires (G const& g, game_state_t<G> const& s, game_player_t<G> const& p) {
        { g.initial() } -> std::same_as<game_state_t<G>>;
        { g.is_terminal(s) } -> std::same_as<bool>;
        { g.utility(s, p) } -> std::totally_ordered;
};

} // namespace tabula

#endif // TABULA_GAME_GAME_HPP
