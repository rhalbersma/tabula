//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_SHOGI_HPP
#define GAMES_SHOGI_HPP

#include <tabula/board.hpp>  // board
#include <tabula/region.hpp> // origin, rect, region

namespace games::shogi {

inline constexpr auto standard = tabula::board{.region = tabula::region(tabula::rect(9, 9), tabula::origin::upper_R), .notation = 's'};

// https://en.wikipedia.org/wiki/Minishogi
inline constexpr auto minishogi = tabula::board{.region = tabula::region(tabula::rect(5, 5), tabula::origin::upper_R), .notation = 's'};

} // namespace games::shogi

#endif // GAMES_SHOGI_HPP
