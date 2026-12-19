//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_GAME_DETAIL_TRANSITION_HPP
#define TABULA_GAME_DETAIL_TRANSITION_HPP

#include <tabula/game/detail/action.hpp>         // action
#include <tabula/game/detail/sized_range_of.hpp> // sized_range_of
#include <tabula/game/detail/state.hpp>          // state
#include <concepts>                              // same_as
#include <cstddef>                               // size_t
#include <type_traits>                           // remove_cvref_t

namespace tabula {

// The state and action types of a transition; specialize it for a transition that does not name them as members.
template<class T>
struct transition_traits
{};

template<class T>
        requires requires { typename T::state_type; typename T::action_type; }
struct transition_traits<T>
{
        // NOLINTNEXTLINE(readability-redundant-typename): clang-cl's -Wc++20-compat rejects the bare dependent name.
        using state_type = typename T::state_type;
        // NOLINTNEXTLINE(readability-redundant-typename): clang-cl's -Wc++20-compat rejects the bare dependent name.
        using action_type = typename T::action_type;
};

template<class T>
// NOLINTNEXTLINE(readability-redundant-typename): clang-cl's -Wc++20-compat rejects the bare dependent name.
using transition_state_t = typename transition_traits<std::remove_cvref_t<T>>::state_type;

template<class T>
// NOLINTNEXTLINE(readability-redundant-typename): clang-cl's -Wc++20-compat rejects the bare dependent name.
using transition_action_t = typename transition_traits<std::remove_cvref_t<T>>::action_type;

// The actions out of a state, generated, sized and tested for none, and the state each one leads to.
template<class T>
concept transition = state<transition_state_t<T>> and action<transition_action_t<T>> and requires (T const& t, transition_state_t<T> const& s, transition_action_t<T> const& a) {
        { t.generate(s) } -> detail::sized_range_of<transition_action_t<T>>;
        { t.size(s) } -> std::same_as<std::size_t>;
        { t.empty(s) } -> std::same_as<bool>;
        { t.apply(s, a) } -> std::same_as<transition_state_t<T>>;
};

} // namespace tabula

#endif // TABULA_GAME_DETAIL_TRANSITION_HPP
