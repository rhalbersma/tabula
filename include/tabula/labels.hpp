//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_LABELS_HPP
#define TABULA_LABELS_HPP

// the ways a board can name its squares
#include <tabula/labels/labels.hpp> // IWYU pragma: export; labels

// one header per way, in the order the enumeration lists them
#include <tabula/labels/algebraic.hpp>  // IWYU pragma: export; from_algebraic, to_algebraic
#include <tabula/labels/battleship.hpp> // IWYU pragma: export; from_battleship, to_battleship
#include <tabula/labels/numeric.hpp>    // IWYU pragma: export; from_numeric, to_numeric
#include <tabula/labels/othello.hpp>    // IWYU pragma: export; from_othello, to_othello
#include <tabula/labels/shogi.hpp>      // IWYU pragma: export; from_shogi, to_shogi

#endif // TABULA_LABELS_HPP
