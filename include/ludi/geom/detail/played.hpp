//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_PLAYED_HPP
#define LUDI_GEOM_DETAIL_PLAYED_HPP

#include <cstdint> // int8_t

namespace ludi {

// The squares a board plays on: all of them, or the colour of its chequer whose file plus rank has this parity.
enum class played : std::int8_t
{
        all  = -1,
        even = 0, // a1 plays, as in international draughts
        odd  = 1, // a1 does not, as in Italian draughts
};

} // namespace ludi

#endif // LUDI_GEOM_DETAIL_PLAYED_HPP
