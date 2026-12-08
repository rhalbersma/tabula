//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_COMPASS_HPP
#define TABULA_COMPASS_HPP

#include <cstdint> // uint8_t

namespace tabula {

// The eight directions of an embedding, clockwise from north, as they index its directions, strides and rays.
enum class compass : std::uint8_t
{
        N,
        NE,
        E,
        SE,
        S,
        SW,
        W,
        NW,
};

} // namespace tabula

#endif // TABULA_COMPASS_HPP
