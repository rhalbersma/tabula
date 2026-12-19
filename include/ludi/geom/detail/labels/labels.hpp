//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_LABELS_LABELS_HPP
#define LUDI_GEOM_DETAIL_LABELS_LABELS_HPP

namespace ludi {

// How a board names its squares; each value is the letter that asks for it in a format spec.
enum class labels : char
{
        algebraic  = 'a', // a1 from the bottom left
        battleship = 'b', // A1 from the top left
        numeric    = 'd', // 1 upward over the played squares, from the board's origin
        othello    = 'o', // a1 from the top left
        shogi      = 's', // 1a from the top right
};

} // namespace ludi

#endif // LUDI_GEOM_DETAIL_LABELS_LABELS_HPP
