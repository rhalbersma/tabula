//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_PADDED_HPP
#define LUDI_GEOM_DETAIL_PADDED_HPP

namespace ludi {

// The columns and rows of sentinels around a board's embedding, each side named by itself.
struct padded
{
        int top    = 0;
        int right  = 0;
        int bottom = 0;
        int left   = 0;

        [[nodiscard]] friend auto operator==(padded const&, padded const&) -> bool = default;
};

} // namespace ludi

#endif // LUDI_GEOM_DETAIL_PADDED_HPP
