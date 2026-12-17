//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_GAME_DETAIL_SIZED_RANGE_OF_HPP
#define TABULA_GAME_DETAIL_SIZED_RANGE_OF_HPP

#include <concepts> // same_as
#include <ranges>   // forward_range, range_value_t, sized_range

namespace tabula::detail {

// A range that can be walked more than once and knows its size, with elements of type V.
template<class R, class V>
concept sized_range_of = std::ranges::forward_range<R> and std::ranges::sized_range<R> and std::same_as<std::ranges::range_value_t<R>, V>;

} // namespace tabula::detail

#endif // TABULA_GAME_DETAIL_SIZED_RANGE_OF_HPP
