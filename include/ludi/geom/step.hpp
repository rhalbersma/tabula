//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_STEP_HPP
#define LUDI_GEOM_STEP_HPP

#include <ludi/geom/detail/compass.hpp>   // compass
#include <ludi/geom/detail/embedding.hpp> // embedding
#include <ludi/geom/detail/index.hpp>     // index
#include <ludi/geom/detail/square.hpp>    // operator+, square
#include <cstddef>                        // ptrdiff_t, size_t

namespace ludi {

// N steps along a compass point of the board, the orthogonal ones two squares long on a chequer.
template<compass D, int N = 1>
[[nodiscard]] constexpr auto step(embedding const& e, square sq) noexcept
        -> square
{
        return sq + (N * e.direction(D));
}

// N steps along a compass point of the board, as an addition of N strides; the place reached lies in the padded grid.
template<compass D, int N = 1, embedding E>
[[nodiscard]] constexpr auto step(index<E> i) noexcept
        -> index<E>
{
        constexpr auto stride = static_cast<std::ptrdiff_t>(N) * E.stride(D);
        return index<E>(static_cast<std::size_t>(static_cast<std::ptrdiff_t>(static_cast<std::size_t>(i)) + stride));
}

} // namespace ludi

#endif // LUDI_GEOM_STEP_HPP
