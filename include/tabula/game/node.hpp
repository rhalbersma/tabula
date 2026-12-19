//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_GAME_NODE_HPP
#define TABULA_GAME_NODE_HPP

#include <tabula/game/detail/action.hpp>     // action
#include <tabula/game/detail/state.hpp>      // state
#include <tabula/game/detail/transition.hpp> // transition, transition_action_t, transition_state_t
#include <algorithm>                         // reverse
#include <cstddef>                           // ptrdiff_t, size_t
#include <optional>                          // optional
#include <ranges>                            // enable_borrowed_range, view_interface, views::take
#include <utility>                           // move
#include <vector>                            // vector

namespace tabula {

template<class Node>
class history_view;

// A state in a search tree, with the action it was reached by, its parent, its ply from the root and its path cost.
template<state State, action Action, class Cost = std::size_t>
class node
{
        State m_state;
        std::optional<Action> m_action;
        node const* m_parent = nullptr;
        std::size_t m_ply    = 0;
        Cost m_path_cost{};

public:
        using state_type  = State;
        using action_type = Action;
        using cost_type   = Cost;

        // The root without a parent; a child of a parent that outlives it, reached by an action at a step cost.
        constexpr explicit node(State s, std::optional<Action> a = std::nullopt, node const* parent = nullptr, Cost step_cost = Cost{1})
                : m_state(std::move(s))
                , m_action(std::move(a))
                , m_parent(parent)
                , m_ply(parent ? parent->m_ply + 1 : 0)
                , m_path_cost(parent ? parent->m_path_cost + step_cost : Cost{})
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

        [[nodiscard]] constexpr auto ply() const noexcept
                -> std::size_t
        {
                return m_ply;
        }

        [[nodiscard]] constexpr auto path_cost() const noexcept
                -> Cost const&
        {
                return m_path_cost;
        }

        // This node and its ancestors, newest first, down to the root.
        [[nodiscard]] constexpr auto history() const noexcept
                -> history_view<node>
        {
                return history_view<node>(*this);
        }

        // The actions from the root to this node, in the order they were taken.
        [[nodiscard]] constexpr auto solution() const
                -> std::vector<Action>
        {
                auto actions = std::vector<Action>();
                actions.reserve(m_ply);
                for (auto const& n : history() | std::views::take(m_ply)) {
                        actions.push_back(*n.action()); // NOLINT(bugprone-unchecked-optional-access): every node above the root was reached by an action
                }
                std::ranges::reverse(actions);
                return actions;
        }
};

// Steps from a node to its parent, a ply at a time; past the root it equals the default-constructed end.
template<class Node>
class history_iterator
{
        Node const* m_node = nullptr;

public:
        using value_type      = Node;
        using difference_type = std::ptrdiff_t;

        history_iterator() = default;

        constexpr explicit history_iterator(Node const& n) noexcept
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
                -> history_iterator&
        {
                m_node = m_node->parent();
                return *this;
        }

        constexpr auto operator++(int) noexcept
                -> history_iterator
        {
                auto const old = *this;
                ++*this;
                return old;
        }

        [[nodiscard]] friend auto operator==(history_iterator const&, history_iterator const&) -> bool = default;
};

// A node and its ancestors, newest first, down to the root; the nodes must outlive it.
template<class Node>
class history_view : public std::ranges::view_interface<history_view<Node>>
{
        Node const* m_node = nullptr;

public:
        history_view() = default;

        constexpr explicit history_view(Node const& n) noexcept
                : m_node(&n)
        {}

        [[nodiscard]] constexpr auto begin() const noexcept
                -> history_iterator<Node>
        {
                return history_iterator<Node>(*m_node);
        }

        [[nodiscard]] constexpr auto end() const noexcept
                -> history_iterator<Node>
        {
                return history_iterator<Node>();
        }

        [[nodiscard]] constexpr auto size() const noexcept
                -> std::size_t
        {
                return m_node->ply() + 1;
        }
};

template<class Node>
history_view(Node const&) -> history_view<Node>;

// The children of a node, one per action the transition generates in its state, each a step of unit cost.
template<transition T, class Cost>
[[nodiscard]] constexpr auto expand(T const& t, node<transition_state_t<T>, transition_action_t<T>, Cost> const& n)
        -> std::vector<node<transition_state_t<T>, transition_action_t<T>, Cost>>
{
        auto children = std::vector<node<transition_state_t<T>, transition_action_t<T>, Cost>>();
        children.reserve(t.size(n.state()));
        for (auto const& a : t.generate(n.state())) {
                children.emplace_back(t.apply(n.state(), a), a, &n);
        }
        return children;
}

} // namespace tabula

template<class Node>
constexpr bool std::ranges::enable_borrowed_range<tabula::history_view<Node>> = true;

#endif // TABULA_GAME_NODE_HPP
