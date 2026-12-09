//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_DETAIL_OPER_HPP
#define TABULA_DETAIL_OPER_HPP

namespace tabula::detail {

// What a term of a region does with its block, spelt as the operator that writes it.
enum class oper : char
{
        cut = '-',
        add = '+',
};

} // namespace tabula::detail

#endif // TABULA_DETAIL_OPER_HPP
