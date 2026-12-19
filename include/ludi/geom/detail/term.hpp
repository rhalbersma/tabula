//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_TERM_HPP
#define LUDI_GEOM_DETAIL_TERM_HPP

#include <ludi/geom/detail/oper.hpp> // oper
#include <ludi/geom/detail/rect.hpp> // rect

namespace ludi::detail {

// One block of a region as written, and whether it is added or cut.
struct term
{
        ludi::rect rect;
        detail::oper oper = detail::oper::cut;

        [[nodiscard]] friend auto operator==(term const&, term const&) -> bool = default;
};

} // namespace ludi::detail

#endif // LUDI_GEOM_DETAIL_TERM_HPP
