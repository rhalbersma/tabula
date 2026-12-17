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
#include <cstddef>                    // ptrdiff_t, size_t
#include <iterator>                   // default_sentinel_t
#include <optional>                   // optional
#include <ranges>                     // enable_borrowed_range, view_interface
#include <utility>                    // move
#include <vector>                     // vector

namespace tabula {

template<class Node>
class node_range;

// A state in a search tree, with the action it was reached by, its parent node, its depth and its path cost.
template<state State, action Action, class Cost = std::size_t>
class node
{
        State m_state;
        std::optional<Action> m_action;
        node const* m_parent = nullptr;
        std::size_t m_depth  = 0;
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
        constexpr node(State s, Action a, node const& parent, Cost step_cost = Cost{1})
                : m_state(std::move(s))
                , m_action(std::move(a))
                , m_parent(&parent)
                , m_depth(parent.m_depth + 1)
                , m_path_cost(parent.m_path_cost + step_cost)
        {}

        [[nodiscard]] constexpr auto state() const noexcept
                -> State const&
        {
                return m_state;
        }

        [[nodiscard]] constexpr auto action() const noexcept
                -> std::optional<Action> const&
        {
                return m_action;
        }

        [[nodiscard]] constexpr auto parent() const noexcept
                -> node const*
        {
                return m_parent;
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
                for (auto const& n : node_range<node>(*this)) {
                        actions.push_back(*n.action()); // NOLINT(bugprone-unchecked-optional-access): the range ends at the root, the one node without an action
                }
                std::ranges::reverse(actions);
                return actions;
        }
};

// Walks from a node toward the root, a ply at a time, and ends at the root, which no action reached.
template<class Node>
class node_iterator
{
        Node const* m_node = nullptr;

public:
        using value_type      = Node;
        using difference_type = std::ptrdiff_t;

        node_iterator() = default;

        constexpr explicit node_iterator(Node const& n) noexcept
                : m_node(&n)
        {}

        [[nodiscard]] constexpr auto operator*() const noexcept
                -> Node const&
        {
                return *m_node;
        }

        [[nodiscard]] constexpr auto operator->() const noexcept
                -> Node const*
        {
                return m_node;
        }

        constexpr auto operator++() noexcept
                -> node_iterator&
        {
                m_node = m_node->parent();
                return *this;
        }

        constexpr auto operator++(int) noexcept
                -> node_iterator
        {
                auto const old = *this;
                ++*this;
                return old;
        }

        [[nodiscard]] friend auto operator==(node_iterator const&, node_iterator const&) -> bool = default;

        [[nodiscard]] friend constexpr auto operator==(node_iterator const& it, std::default_sentinel_t) noexcept
                -> bool
        {
                return not it.m_node->action().has_value();
        }
};

// The nodes from one up to the root's child, one per action on the path, which the parents keep alive.
template<class Node>
class node_range : public std::ranges::view_interface<node_range<Node>>
{
        Node const* m_node = nullptr;

public:
        node_range() = default;

        constexpr explicit node_range(Node const& n) noexcept
                : m_node(&n)
        {}

        [[nodiscard]] constexpr auto begin() const noexcept
                -> node_iterator<Node>
        {
                return node_iterator<Node>(*m_node);
        }

        [[nodiscard]] constexpr auto end() const noexcept
                -> std::default_sentinel_t
        {
                return std::default_sentinel;
        }

        [[nodiscard]] constexpr auto size() const noexcept
                -> std::size_t
        {
                return m_node->depth();
        }
};

template<class Node>
node_range(Node const&) -> node_range<Node>;

// The children of a node, one per action the transition generates in its state, each a step of unit cost.
template<transition T, class Cost>
[[nodiscard]] constexpr auto expand(T const& t, node<transition_state_t<T>, transition_action_t<T>, Cost> const& n)
        -> std::vector<node<transition_state_t<T>, transition_action_t<T>, Cost>>
{
        auto children = std::vector<node<transition_state_t<T>, transition_action_t<T>, Cost>>();
        children.reserve(t.size(n.state()));
        for (auto const& a : t.generate(n.state())) {
                children.emplace_back(t.apply(n.state(), a), a, n);
        }
        return children;
}

} // namespace tabula

template<class Node>
constexpr bool std::ranges::enable_borrowed_range<tabula::node_range<Node>> = true;

#endif // TABULA_GAME_NODE_HPP
