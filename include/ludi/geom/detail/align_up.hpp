//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_ALIGN_UP_HPP
#define LUDI_GEOM_DETAIL_ALIGN_UP_HPP

#include <bit>      // has_single_bit
#include <cassert>  // assert
#include <concepts> // unsigned_integral
#include <cstddef>  // size_t

namespace ludi::detail {

// Rounds value up to the next multiple of a power-of-two alignment.
template<std::unsigned_integral T>
[[nodiscard]] constexpr auto align_up(T value, std::size_t alignment) noexcept
        -> T
{
        assert(std::has_single_bit(alignment));
        auto const mask = static_cast<T>(alignment - 1);
        auto const sum  = static_cast<T>(value + mask);
        // The result is representable, said as the addition not having wrapped.
        assert(sum >= value);
        // Subtracting the remainder is what alignment is; & mask is only how a radix-2 type spells % alignment.
        return static_cast<T>(sum - static_cast<T>(sum & mask));
}

} // namespace ludi::detail

#endif // LUDI_GEOM_DETAIL_ALIGN_UP_HPP
