//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_COMPASS_HPP
#define LUDI_GEOM_DETAIL_COMPASS_HPP

#include <cstdint> // uint8_t

namespace ludi {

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

// How many points the compass has, one direction each.
inline constexpr auto compass_points = 8UZ;

} // namespace ludi

#endif // LUDI_GEOM_DETAIL_COMPASS_HPP
