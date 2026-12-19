//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_TUPLE_HPP
#define LUDI_GEOM_TUPLE_HPP

#include <array>       // array
#include <concepts>    // invocable, same_as
#include <functional>  // less
#include <tuple>       // apply, tuple, tuple_cat, tuple_element_t
#include <type_traits> // bool_constant, common_type_t, conditional_t, integral_constant, invoke_result_t, is_empty_v, is_nothrow_copy_constructible_v, is_nothrow_invocable_v

namespace ludi {

template<bool B>
inline constexpr auto bool_c = std::bool_constant<B>{};

template<int N>
inline constexpr auto int_c = std::integral_constant<int, N>{};

template<class T, T... Ns>
inline constexpr auto tuple_c = std::tuple{std::integral_constant<T, Ns>{}...};

constexpr auto for_each(auto tup, auto fun) noexcept
{
        return std::apply([&](auto... args) {
                return (fun(args), ...);
        },
                          tup);
}

[[nodiscard]] constexpr auto transform(auto tup, auto fun) noexcept
{
        return std::apply([=](auto... args) {
                return std::tuple{fun(args)...};
        },
                          tup);
}

// Every element's result has one type, so that they fit an array: a constant's own type differs per element.
template<class Fun, class... Args>
concept transforms_alike = sizeof...(Args) > 0 and (std::invocable<Fun&, Args> and ...) and (std::same_as<std::invoke_result_t<Fun&, Args>, std::invoke_result_t<Fun&, std::tuple_element_t<0, std::tuple<Args...>>>> and ...);

template<class Fun, class Tuple>
inline constexpr auto transforms_to_array = false;

template<class Fun, class... Args>
inline constexpr auto transforms_to_array<Fun, std::tuple<Args...>> = transforms_alike<Fun, Args...>;

template<class Fun, class Tuple>
inline constexpr auto transforms_to_array_nothrow = false;

template<class Fun, class... Args>
inline constexpr auto transforms_to_array_nothrow<Fun, std::tuple<Args...>> = ((std::is_nothrow_copy_constructible_v<Args> and std::is_nothrow_invocable_v<Fun&, Args>) and ...);

// transform's results in a std::array, which a run-time index can subscript.
template<class Tuple, class Fun>
        requires transforms_to_array<Fun, Tuple>
[[nodiscard]] constexpr auto transform_to_array(Tuple tup, Fun&& fun) noexcept(transforms_to_array_nothrow<Fun, Tuple>)
{
        return std::apply([&](auto... args) {
                return std::array{fun(args)...};
        },
                          tup);
}

[[nodiscard]] constexpr auto accumulate(auto tup) noexcept
{
        return std::apply([](auto... args) {
                return (... + args);
        },
                          tup);
}

[[nodiscard]] constexpr auto all_of(auto tup, auto pred) noexcept
        -> bool
{
        return std::apply([=](auto... args) {
                return (... && pred(args));
        },
                          tup);
}

[[nodiscard]] constexpr auto any_of(auto tup, auto pred) noexcept
        -> bool
{
        return std::apply([=](auto... args) {
                return (... || pred(args));
        },
                          tup);
}

// Every element's answer folded with |, without short-circuit: a union where the answers are sets.
[[nodiscard]] constexpr auto any_of_all(auto tup, auto pred) noexcept
{
        return std::apply([=](auto... args) {
                using answer = std::common_type_t<decltype(pred(args))...>;
                if constexpr (std::same_as<answer, bool>) {
                        // Each predicate runs, in order, before any answer is read.
                        auto const answers  = std::array{static_cast<bool>(pred(args))...};
                        constexpr auto none = std::array<bool, sizeof...(args)>{};
                        return answers != none;
                } else {
                        return static_cast<answer>((... | pred(args)));
                }
        },
                          tup);
}

// Whether Pred removes an Arg: by its result type's value, as for bool_c<B>, else by calling it on an empty Arg.
template<class Pred, class Arg>
inline constexpr auto removes = [] -> bool {
        using result = std::invoke_result_t<Pred, Arg>;
        if constexpr (requires { result::value; }) {
                return result::value;
        } else {
                static_assert(std::is_empty_v<Arg>, "a predicate answering in its value needs an element empty of state, such as an integral_constant");
                return Pred()(Arg());
        }
}();

// The result's type depends on which elements go, so each answer is a constant: see removes.
[[nodiscard]] constexpr auto remove_if(auto tup, auto pred) noexcept
{
        return std::apply([=](auto... args) {
                return std::tuple_cat([=] -> std::conditional_t<removes<decltype(pred), decltype(args)>, std::tuple<>, std::tuple<decltype(args)>> {
                        if constexpr (removes<decltype(pred), decltype(args)>) {
                                return {};
                        } else {
                                return {args};
                        }
                }()...);
        },
                          tup);
}

template<class Compare = std::less<>>
[[nodiscard]] constexpr auto min_element(auto tup, Compare cmp = Compare()) noexcept
        -> int
{
        return std::apply([=](auto head, auto... tail) {
                auto min     = head;
                auto element = 0;
                for_each(std::tuple{tail...}, [&, cmp, index = 1](auto arg) mutable {
                        if (cmp(arg, min)) {
                                min     = arg;
                                element = index;
                        }
                        ++index;
                });
                return element;
        },
                          tup);
}

} // namespace ludi

#endif // LUDI_GEOM_TUPLE_HPP
