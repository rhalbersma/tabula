//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_DETAIL_LABEL_HPP
#define TABULA_DETAIL_LABEL_HPP

#include <tabula/detail/board.hpp>             // board
#include <tabula/detail/labels/algebraic.hpp>  // to_algebraic
#include <tabula/detail/labels/battleship.hpp> // to_battleship
#include <tabula/detail/labels/labels.hpp>     // labels
#include <tabula/detail/labels/numeric.hpp>    // to_numeric
#include <tabula/detail/labels/othello.hpp>    // to_othello
#include <tabula/detail/labels/shogi.hpp>      // to_shogi
#include <tabula/detail/square.hpp>            // square
#include <format>                              // format_error
#include <string>                              // string, to_string
#include <utility>                             // to_underlying

namespace tabula::detail {

// Whether a format spec's letter names labels.
[[nodiscard]] constexpr auto is_label_spec(char spec) noexcept
        -> bool
{
        return spec == std::to_underlying(labels::algebraic) or spec == std::to_underlying(labels::battleship) or spec == std::to_underlying(labels::numeric) or spec == std::to_underlying(labels::othello) or spec == std::to_underlying(labels::shogi);
}

// The square's label as the spec's letter asks for it.
template<board B>
[[nodiscard]] auto label(B const& b, square sq, char spec)
        -> std::string
{
        switch (spec) {
                case std::to_underlying(labels::algebraic):
                        return to_algebraic(sq);
                case std::to_underlying(labels::battleship):
                        return to_battleship(b, sq);
                case std::to_underlying(labels::numeric):
                        return std::to_string(to_numeric(b, sq));
                case std::to_underlying(labels::othello):
                        return to_othello(b, sq);
                case std::to_underlying(labels::shogi):
                        return to_shogi(b, sq);
                default:
                        throw std::format_error("a label is a, b, d, o or s");
        }
}

} // namespace tabula::detail

#endif // TABULA_DETAIL_LABEL_HPP
