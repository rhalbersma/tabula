//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_DETAIL_EXPR_HPP
#define LUDI_GEOM_DETAIL_EXPR_HPP

#include <ludi/geom/detail/oper.hpp> // oper
#include <ludi/geom/detail/rect.hpp> // rect
#include <ludi/geom/detail/term.hpp> // term
#include <vector>                    // vector

namespace ludi::detail {

// A region as written: its terms in order, held only while the initialiser that converts it runs.
struct expr
{
        std::vector<term> terms;

        constexpr explicit expr(rect block)
                : terms{term{.rect = block, .oper = oper::add}}
        {}

        [[nodiscard]] friend constexpr auto operator-(expr lhs, rect rhs)
                -> expr
        {
                lhs.terms.push_back({.rect = rhs, .oper = oper::cut});
                return lhs;
        }

        [[nodiscard]] friend constexpr auto operator+(expr lhs, rect rhs)
                -> expr
        {
                lhs.terms.push_back({.rect = rhs, .oper = oper::add});
                return lhs;
        }
};

} // namespace ludi::detail

#endif // LUDI_GEOM_DETAIL_EXPR_HPP
