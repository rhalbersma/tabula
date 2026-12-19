//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_DETAIL_LABELLED_HPP
#define TABULA_DETAIL_LABELLED_HPP

#include <tabula/detail/board.hpp>  // board
#include <tabula/detail/square.hpp> // square

namespace tabula {

// A square with the board that names it, for formatting in the board's labels.
template<board B>
struct labelled
{
        B board;
        tabula::square square;
};

// MSVC deduces no class template argument from an aggregate's members.
template<board B>
labelled(B, square) -> labelled<B>;

} // namespace tabula

#endif // TABULA_DETAIL_LABELLED_HPP
