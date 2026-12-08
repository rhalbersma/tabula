//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_DETAIL_TERM_HPP
#define TABULA_DETAIL_TERM_HPP

#include <tabula/detail/oper.hpp> // oper
#include <tabula/rect.hpp>        // rect

namespace tabula::detail {

// One block of a region as written, and whether it is added or cut.
struct term
{
        tabula::rect rect = {};
        detail::oper oper = detail::oper::cut;

        [[nodiscard]] friend auto operator==(term const&, term const&) -> bool = default;
};

} // namespace tabula::detail

#endif // TABULA_DETAIL_TERM_HPP
