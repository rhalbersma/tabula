//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef LUDI_GEOM_BIT_BOARD_HPP
#define LUDI_GEOM_BIT_BOARD_HPP

#include <ludi/geom/detail/bit_board.hpp> // bit_board, embedding_of, first_index, index_embedding, ray_sets, square_set, stays, wraps
#include <ludi/geom/detail/compass.hpp>   // compass
#include <ludi/geom/detail/embedding.hpp> // embedding
#include <ludi/geom/detail/index.hpp>     // index
#include <ludi/geom/detail/rect.hpp>      // rect
#include <ludi/geom/detail/square.hpp>    // square
#include <xstd/bits/bit/shl.hpp>          // shl
#include <concepts>                       // same_as
#include <cstddef>                        // ptrdiff_t, size_t
#include <utility>                        // to_underlying

namespace ludi {

// A set of an embedding's squares, one bit per index from the first square's, in the narrowest blocks that hold them.
template<embedding E>
using bit_board = detail::bit_board<E>;

// A bit_board of whichever embedding its keys belong to.
template<class B>
concept bit_board_type = requires { typename B::key_type; } and std::same_as<B, bit_board<detail::index_embedding<typename B::key_type>::value>>;

// Every square of the board.
template<embedding E>
[[nodiscard]] constexpr auto squares() noexcept
        -> bit_board<E>
{
        return detail::square_set<E>;
}

// The board's squares within a zone, such as a promotion rank or the squares a side sets up on.
template<embedding E>
[[nodiscard]] constexpr auto squares(rect zone)
        -> bit_board<E>
{
        auto set = bit_board<E>{};
        for (index<E> const i : squares<E>()) {
                if (zone.contains(static_cast<square>(i))) {
                        set.insert(i);
                }
        }
        return set;
}

// The board's squares on one rank, numbered as the board numbers its squares.
template<embedding E>
[[nodiscard]] constexpr auto rank(int r)
        -> bit_board<E>
{
        auto set = bit_board<E>{};
        for (index<E> const i : squares<E>()) {
                if (static_cast<square>(i).rank == r) {
                        set.insert(i);
                }
        }
        return set;
}

// The board's squares on one file, numbered as the board numbers its squares.
template<embedding E>
[[nodiscard]] constexpr auto file(int f)
        -> bit_board<E>
{
        auto set = bit_board<E>{};
        for (index<E> const i : squares<E>()) {
                if (static_cast<square>(i).file == f) {
                        set.insert(i);
                }
        }
        return set;
}

// The squares whose N steps along D leave the board.
template<embedding E, compass D, int N = 1>
[[nodiscard]] constexpr auto edge() noexcept
        -> bit_board<E>
{
        return detail::square_set<E> - detail::stays<E, D, N>;
}

// Every member N steps along D, as one shift; where the padding is too narrow for the step, the edge is masked first.
template<compass D, int N = 1, bit_board_type B>
[[nodiscard]] constexpr auto step(B b) noexcept
        -> B
{
        constexpr auto E = detail::embedding_of<B>;
        if constexpr (detail::wraps<E, D, N>) {
                b &= detail::stays<E, D, N>;
        }
        return xstd::shl(b, static_cast<std::ptrdiff_t>(N) * E.stride(D));
}

// The squares the generators slide to along D through empty squares, the generators included, as an occluded fill.
template<compass D, bit_board_type B>
[[nodiscard]] constexpr auto slide(B gen, B const& empty) noexcept
        -> B
{
        auto flood = gen;
        while (not(gen = step<D>(gen) & empty).empty()) {
                flood |= gen;
        }
        return flood;
}

// The squares from which a hop along D passes over a member of over and lands on a member of onto.
template<compass D, bit_board_type B>
[[nodiscard]] constexpr auto hop_from(B const& over, B const& onto) noexcept
        -> B
{
        return step<D, -1>(over) & step<D, -2>(onto);
}

// The members of over that a hop along D passes over to land on a member of onto.
template<compass D, bit_board_type B>
[[nodiscard]] constexpr auto hop_over(B const& over, B const& onto) noexcept
        -> B
{
        return over & step<D, -1>(onto);
}

// The squares a slider passes along D from a square of the board, on an empty board.
template<compass D, embedding E>
[[nodiscard]] constexpr auto ray(index<E> i) noexcept
        -> bit_board<E> const&
{
        return detail::ray_sets<E>[std::to_underlying(D)][static_cast<std::size_t>(i) - detail::first_index<E>];
}

// The nearest member along D, of a set that is not empty.
template<compass D, bit_board_type B>
[[nodiscard]] constexpr auto nearest(B const& b) noexcept
        -> index<detail::embedding_of<B>>
{
        return detail::embedding_of<B>.stride(D) > 0 ? b.front() : b.back();
}

// The farthest member along D, of a set that is not empty.
template<compass D, bit_board_type B>
[[nodiscard]] constexpr auto farthest(B const& b) noexcept
        -> index<detail::embedding_of<B>>
{
        return detail::embedding_of<B>.stride(D) > 0 ? b.back() : b.front();
}

} // namespace ludi

#endif // LUDI_GEOM_BIT_BOARD_HPP
