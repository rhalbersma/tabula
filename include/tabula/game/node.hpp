//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_GAME_NODE_HPP
#define TABULA_GAME_NODE_HPP

#include <tabula/game/action.hpp>     // action
#include <tabula/game/state.hpp>      // state
#include <tabula/game/transition.hpp> // transition, transition_action_t, transition_state_t
#include <algorithm>                  // reverse
#include <concepts>                   // same_as
#include <cstddef>                    // size_t
#include <optional>                   // optional
#include <utility>                    // move
#include <vector>                     // vector

namespace tabula {

// A state in a search tree, with the node and the action it was reached by, its depth and its path cost.
template<state State, action Action, class Cost = std::size_t>
class node
{
        State m_state;
        node const* m_parent = nullptr;
        std::optional<Action> m_action;
        std::size_t m_depth = 0;
        Cost m_path_cost{};

public:
        using state_type  = State;
        using action_type = Action;
        using cost_type   = Cost;

        // The root, reached by no action.
        constexpr explicit node(State s)
                : m_state(std::move(s))
        {}

        // The child that an action leads to from its parent, which must outlive it.
        constexpr node(node const& parent, Action a, State s, Cost step_cost = Cost{1})
                : m_state(std::move(s))
                , m_parent(&parent)
                , m_action(std::move(a))
                , m_depth(parent.m_depth + 1)
                , m_path_cost(parent.m_path_cost + step_cost)
        {}

        [[nodiscard]] constexpr auto state() const noexcept
                -> State const&
        {
                return m_state;
        }

        [[nodiscard]] constexpr auto parent() const noexcept
                -> node const*
        {
                return m_parent;
        }

        [[nodiscard]] constexpr auto action() const noexcept
                -> std::optional<Action> const&
        {
                return m_action;
        }

        [[nodiscard]] constexpr auto depth() const noexcept
                -> std::size_t
        {
                return m_depth;
        }

        [[nodiscard]] constexpr auto path_cost() const noexcept
                -> Cost const&
        {
                return m_path_cost;
        }

        // The actions from the root to this node, in the order they were taken.
        [[nodiscard]] constexpr auto solution() const
                -> std::vector<Action>
        {
                auto actions = std::vector<Action>();
                actions.reserve(m_depth);
                for (auto const* n = this; n->m_action.has_value(); n = n->m_parent) {
                        actions.push_back(*n->m_action);
                }
                std::ranges::reverse(actions);
                return actions;
        }
};

// The children of a node, one per action the transition generates in its state, each a step of unit cost.
template<transition T, class Cost>
[[nodiscard]] constexpr auto expand(T const& t, node<transition_state_t<T>, transition_action_t<T>, Cost> const& n)
        -> std::vector<node<transition_state_t<T>, transition_action_t<T>, Cost>>
{
        auto children = std::vector<node<transition_state_t<T>, transition_action_t<T>, Cost>>();
        children.reserve(t.size(n.state()));
        for (auto const& a : t.generate(n.state())) {
                children.emplace_back(n, a, t.apply(n.state(), a));
        }
        return children;
}

} // namespace tabula

#endif // TABULA_GAME_NODE_HPP
