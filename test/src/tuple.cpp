//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <tabula/tuple.hpp>         // any_of_all, bool_c, int_c, remove_if, transform_to_array, tuple_c
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK
#include <array>                    // array
#include <bitset>                   // bitset
#include <climits>                  // CHAR_BIT
#include <ranges>                   // views::iota
#include <tuple>                    // tuple
#include <type_traits>              // integral_constant, is_invocable_v, is_same_v

using namespace tabula;

BOOST_AUTO_TEST_SUITE(Tuple)

constexpr auto is_even = [](auto n) { return bool_c<n % 2 == 0>; };

constexpr auto is_constant = [](auto x) { return bool_c<not std::is_same_v<decltype(x), int>>; };

BOOST_AUTO_TEST_CASE(RemoveIfKeepsTheRestInOrder)
{
        constexpr auto odd = remove_if(tuple_c<int, 1, 2, 3, 4>, is_even);
        static_assert(std::is_same_v<decltype(odd), std::tuple<std::integral_constant<int, 1>, std::integral_constant<int, 3>> const>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(RemoveIfCanRemoveAllOrNone)
{
        static_assert(std::is_same_v<decltype(remove_if(tuple_c<int, 2, 4>, is_even)), std::tuple<>>);
        static_assert(std::is_same_v<decltype(remove_if(tuple_c<int, 1, 3>, is_even)), std::tuple<std::integral_constant<int, 1>, std::integral_constant<int, 3>>>);
        static_assert(std::is_same_v<decltype(remove_if(std::tuple{}, is_even)), std::tuple<>>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(RemoveIfTakesABoolPredicateOverConstants)
{
        constexpr auto rest = remove_if(tuple_c<int, 1, 2, 3>, [](auto n) { return n == int_c<2>; });
        static_assert(std::is_same_v<decltype(rest), std::tuple<std::integral_constant<int, 1>, std::integral_constant<int, 3>> const>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(RemoveIfKeepsElementValues)
{
        constexpr auto kept = remove_if(std::tuple{int_c<2>, 3, int_c<4>}, is_constant);
        static_assert(kept == std::tuple{3});
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(AnyOfAllUnitesSets)
{
        using bit_set      = std::bitset<CHAR_BIT>;
        constexpr auto bit = [](auto n) { return bit_set{}.set(n); };
        BOOST_CHECK_EQUAL(any_of_all(tuple_c<int, 1, 3, 5>, bit), bit_set{0b0010'1010});
}

BOOST_AUTO_TEST_CASE(AnyOfAllCallsEveryPredicate)
{
        auto calls       = 0;
        auto const found = any_of_all(tuple_c<int, 1, 2, 3>, [&](auto n) { ++calls; return n == 1; });
        static_assert(std::is_same_v<decltype(found), bool const>);
        BOOST_CHECK(found);
        BOOST_CHECK_EQUAL(calls, 3);
        BOOST_CHECK(not any_of_all(tuple_c<int, 1, 2, 3>, [](auto n) { return n == 0; }));
        BOOST_CHECK(any_of_all(tuple_c<int, 1, 2, 3>, [](auto n) { return n == 3; }));
}

constexpr auto value_of = [](auto n) noexcept { return n.value; };

BOOST_AUTO_TEST_CASE(TransformToArrayIndexesAtRunTime)
{
        constexpr auto squares = transform_to_array(tuple_c<int, 1, 2, 3>, [](auto n) noexcept { return n * n; });
        static_assert(std::is_same_v<decltype(squares), std::array<int, 3> const>);
        for (auto const index : std::views::iota(0UZ, squares.size())) {
                BOOST_CHECK_EQUAL(squares[index], static_cast<int>((index + 1UZ) * (index + 1UZ)));
        }
}

BOOST_AUTO_TEST_CASE(TransformToArrayCallsTheFunctionItIsGiven)
{
        auto calls        = 0;
        auto count        = [&](auto n) { ++calls; return n.value; };
        auto const values = transform_to_array(tuple_c<int, 4, 5>, count);
        BOOST_CHECK(values == (std::array{4, 5}));
        BOOST_CHECK_EQUAL(calls, 2);
}

BOOST_AUTO_TEST_CASE(TransformToArrayThrowsWhatItsFunctionThrows)
{
        static_assert(noexcept(transform_to_array(tuple_c<int, 1>, value_of)));
        static_assert(not noexcept(transform_to_array(tuple_c<int, 1>, [](auto n) { return n.value; })));
        BOOST_CHECK(true);
}

// The constants themselves differ in type per element, so they need their values taken to share an array.
BOOST_AUTO_TEST_CASE(TransformToArrayRejectsResultsOfDifferentTypes)
{
        constexpr auto identity  = [](auto n) { return n; };
        constexpr auto transform = [](auto t, auto f) -> decltype(transform_to_array(t, f)) { return transform_to_array(t, f); };
        static_assert(not std::is_invocable_v<decltype(transform), decltype(tuple_c<int, 1, 2>), decltype(identity)>);
        static_assert(std::is_invocable_v<decltype(transform), decltype(tuple_c<int, 1, 2>), decltype(value_of)>);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
