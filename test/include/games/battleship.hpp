//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef GAMES_BATTLESHIP_HPP
#define GAMES_BATTLESHIP_HPP

#include <tabula/board.hpp>  // board
#include <tabula/region.hpp> // rect

namespace games::battleship {

inline constexpr auto standard = tabula::board{.region = tabula::rect(10, 10), .notation = 'b'};

} // namespace games::battleship

#endif // GAMES_BATTLESHIP_HPP
