//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_LABELS_HPP
#define LUDI_GEOM_LABELS_HPP

// the ways a board can name its squares
#include <ludi/geom/labels/labels.hpp> // IWYU pragma: export; labels

// one header per way, in the order the enumeration lists them
#include <ludi/geom/labels/algebraic.hpp>  // IWYU pragma: export; from_algebraic, to_algebraic
#include <ludi/geom/labels/battleship.hpp> // IWYU pragma: export; from_battleship, to_battleship
#include <ludi/geom/labels/numeric.hpp>    // IWYU pragma: export; from_numeric, to_numeric
#include <ludi/geom/labels/othello.hpp>    // IWYU pragma: export; from_othello, to_othello
#include <ludi/geom/labels/shogi.hpp>      // IWYU pragma: export; from_shogi, to_shogi

#endif // LUDI_GEOM_LABELS_HPP
