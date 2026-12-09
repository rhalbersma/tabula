//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_BITBOARD_HPP
#define TABULA_BITBOARD_HPP

#include <tabula/compass.hpp>         // compass
#include <tabula/detail/bitboard.hpp> // bitboard, embedding_of, first_index, index_embedding, ray_sets, square_set, stays, wraps
#include <tabula/embedding.hpp>       // embedding
#include <tabula/index.hpp>           // index
#include <tabula/rect.hpp>            // rect
#include <tabula/square.hpp>          // square
#include <xstd/bits/bit/shl.hpp>      // shl
#include <concepts>                   // same_as
#include <cstddef>                    // ptrdiff_t, size_t
#include <utility>                    // to_underlying

namespace tabula {

// A set of an embedding's squares, one bit per index from the first square's, in the narrowest blocks that hold them.
template<embedding E>
using bitboard = detail::bitboard<E>;

// A bitboard of whichever embedding its keys belong to.
template<class B>
concept bitboard_type = requires { typename B::key_type; } and std::same_as<B, bitboard<detail::index_embedding<typename B::key_type>::value>>;

// Every square of the board.
template<embedding E>
[[nodiscard]] constexpr auto squares() noexcept
        -> bitboard<E> const&
{
        return detail::square_set<E>;
}

// The board's squares within a zone, such as a promotion rank or the squares a side sets up on.
template<embedding E>
[[nodiscard]] constexpr auto squares(rect zone) noexcept
        -> bitboard<E>
{
        auto set = bitboard<E>{};
        for (index<E> const i : detail::square_set<E>) {
                if (zone.contains(static_cast<square>(i))) {
                        set.insert(i);
                }
        }
        return set;
}

// The board's squares on one rank, numbered as the board numbers its squares.
template<embedding E>
[[nodiscard]] constexpr auto rank(int r) noexcept
        -> bitboard<E>
{
        auto set = bitboard<E>{};
        for (index<E> const i : detail::square_set<E>) {
                if (static_cast<square>(i).rank == r) {
                        set.insert(i);
                }
        }
        return set;
}

// The board's squares on one file, numbered as the board numbers its squares.
template<embedding E>
[[nodiscard]] constexpr auto file(int f) noexcept
        -> bitboard<E>
{
        auto set = bitboard<E>{};
        for (index<E> const i : detail::square_set<E>) {
                if (static_cast<square>(i).file == f) {
                        set.insert(i);
                }
        }
        return set;
}

// The squares whose N steps along D leave the board.
template<embedding E, compass D, int N = 1>
[[nodiscard]] constexpr auto edge() noexcept
        -> bitboard<E>
{
        return detail::square_set<E> - detail::stays<E, D, N>;
}

// Every member N steps along D, as one shift; where the padding is too narrow for the step, the edge is masked first.
template<compass D, int N = 1, bitboard_type B>
[[nodiscard]] constexpr auto step(B b) noexcept
        -> B
{
        constexpr auto E = detail::embedding_of<B>;
        if constexpr (detail::wraps<E, D, N>) {
                b &= detail::stays<E, D, N>;
        }
        return xstd::shl(b, static_cast<std::ptrdiff_t>(N) * E.stride(D));
}

// The squares the generators reach along D through empty squares, the generators included.
template<compass D, bitboard_type B>
[[nodiscard]] constexpr auto fill(B gen, B const& empty) noexcept
        -> B
{
        auto flood = gen;
        while (not(gen = step<D>(gen) & empty).empty()) {
                flood |= gen;
        }
        return flood;
}

// The squares a slider passes along D from a square of the board, on an empty board.
template<compass D, embedding E>
[[nodiscard]] constexpr auto ray(index<E> i) noexcept
        -> bitboard<E> const&
{
        return detail::ray_sets<E>[std::to_underlying(D)][static_cast<std::size_t>(i) - detail::first_index<E>];
}

// The nearest member along D, of a set that is not empty.
template<compass D, bitboard_type B>
[[nodiscard]] constexpr auto nearest(B const& b) noexcept
        -> typename B::key_type
{
        return detail::embedding_of<B>.stride(D) > 0 ? b.front() : b.back();
}

// The farthest member along D, of a set that is not empty.
template<compass D, bitboard_type B>
[[nodiscard]] constexpr auto farthest(B const& b) noexcept
        -> typename B::key_type
{
        return detail::embedding_of<B>.stride(D) > 0 ? b.back() : b.front();
}

} // namespace tabula

#endif // TABULA_BITBOARD_HPP
