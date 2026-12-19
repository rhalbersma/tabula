//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_GAME_DETAIL_ACTION_HPP
#define TABULA_GAME_DETAIL_ACTION_HPP

#include <compare>  // strong_ordering
#include <concepts> // regular, three_way_comparable

namespace tabula {

// A move as a transition lists it, a regular value ordered by <=>, so that it keys ordered containers.
template<class A>
concept action = std::regular<A> and std::three_way_comparable<A, std::strong_ordering>;

} // namespace tabula

#endif // TABULA_GAME_DETAIL_ACTION_HPP
