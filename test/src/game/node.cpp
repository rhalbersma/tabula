//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/connect_four.hpp>   // state, transition
#include <tabula/game/node.hpp>     // expand, history_view, node
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <iterator>                 // next
#include <ranges>                   // borrowed_range, common_range, distance, forward_range, sized_range, view
#include <vector>                   // vector

using namespace tabula;
using namespace games;

BOOST_AUTO_TEST_SUITE(GameNode)

using connect_four_node = node<connect_four::state, int>;

BOOST_AUTO_TEST_CASE(TheRootIsReachedByNoAction)
{
        constexpr auto t = connect_four::transition{};
        auto const root  = connect_four_node(connect_four::state{});
        BOOST_CHECK(not root.action().has_value());
        BOOST_CHECK(root.parent() == nullptr);
        BOOST_CHECK_EQUAL(root.ply(), 0);
        BOOST_CHECK_EQUAL(root.path_cost(), 0);
        BOOST_CHECK(root.solution().empty());
        auto const replayed = connect_four_node(expand(t, root)[3].state());
        BOOST_CHECK(replayed.parent() == nullptr and replayed.ply() == 0 and replayed.path_cost() == 0);
}

BOOST_AUTO_TEST_CASE(ExpandingGivesAChildPerAction)
{
        constexpr auto t    = connect_four::transition{};
        auto const root     = connect_four_node(connect_four::state{});
        auto const children = expand(t, root);
        BOOST_CHECK_EQUAL(children.size(), t.size(root.state()));
        for (auto file = 0; auto const& child : children) {
                BOOST_CHECK(child.state() == t.apply(root.state(), file));
                BOOST_CHECK(child.action() == file);
                BOOST_CHECK(child.parent() == &root);
                BOOST_CHECK_EQUAL(child.ply(), 1);
                BOOST_CHECK_EQUAL(child.path_cost(), 1);
                ++file;
        }
}

BOOST_AUTO_TEST_CASE(TheSolutionIsThePathOfActionsFromTheRoot)
{
        constexpr auto t         = connect_four::transition{};
        auto const root          = connect_four_node(connect_four::state{});
        auto const children      = expand(t, root);
        auto const grandchildren = expand(t, children[3]);
        auto const& leaf         = grandchildren[4];
        BOOST_CHECK((leaf.solution() == std::vector{3, 4}));
        BOOST_CHECK_EQUAL(leaf.ply(), 2);
        BOOST_CHECK_EQUAL(leaf.path_cost(), 2UZ);
}

BOOST_AUTO_TEST_CASE(TheHistoryRunsFromTheNodeDownToTheRoot)
{
        using history = history_view<connect_four_node>;
        static_assert(std::ranges::forward_range<history> and std::ranges::common_range<history> and std::ranges::sized_range<history>);
        static_assert(std::ranges::view<history> and std::ranges::borrowed_range<history>);

        constexpr auto t         = connect_four::transition{};
        auto const root          = connect_four_node(connect_four::state{});
        auto const children      = expand(t, root);
        auto const grandchildren = expand(t, children[3]);
        auto const& leaf         = grandchildren[4];
        auto const h             = leaf.history();
        BOOST_CHECK_EQUAL(h.size(), 3);
        BOOST_CHECK(&h.front() == &leaf);
        BOOST_CHECK(&*std::ranges::next(h.begin()) == &children[3]);
        BOOST_CHECK(&*std::ranges::next(h.begin(), 2) == &root);
        BOOST_CHECK_EQUAL(std::ranges::distance(h), 3);
        BOOST_CHECK_EQUAL(root.history().size(), 1);
        BOOST_CHECK(&root.history().front() == &root);
}

BOOST_AUTO_TEST_SUITE_END()
