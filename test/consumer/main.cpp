//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <tabula/board.hpp>  // basic_board, board
#include <tabula/region.hpp> // rect

auto main() -> int
{
        using namespace tabula;
        using chess = basic_board<board{.region = rect(8, 8)}>;
        static_assert(chess::width == 8);
        static_assert(chess::height == 8);
        static_assert(chess::size == 64);
        return chess::width == 8 && chess::height == 8 ? 0 : 1;
}
