//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_GAME_DETAIL_STATE_HPP
#define TABULA_GAME_DETAIL_STATE_HPP

#include <compare>     // strong_ordering
#include <concepts>    // regular, three_way_comparable
#include <type_traits> // remove_cvref_t
#include <utility>     // declval

namespace tabula {

// A snapshot of play that knows whose turn it is, a regular value ordered by <=>, so that it keys ordered containers.
template<class S>
concept state = std::regular<S> and std::three_way_comparable<S, std::strong_ordering> and requires (S const& s) {
        { s.to_move() } -> std::regular;
};

// The type naming whose turn it is in a state.
template<state S>
using state_player_t = std::remove_cvref_t<decltype(std::declval<S const&>().to_move())>;

} // namespace tabula

#endif // TABULA_GAME_DETAIL_STATE_HPP
