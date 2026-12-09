//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/chess.hpp>             // embedded_10x12, embedded_8x8
#include <games/draughts.hpp>          // board, dumm, embedded_11x10, embedded_13x10, international
#include <games/stratego.hpp>          // classic
#include <tabula/bitboard.hpp>         // bitboard, edge, farthest, file, fill, nearest, rank, ray, squares, step
#include <tabula/compass.hpp>          // compass
#include <tabula/embedding.hpp>        // embedding, least
#include <tabula/index.hpp>            // index
#include <tabula/labels/algebraic.hpp> // from_algebraic
#include <tabula/padded.hpp>           // padded
#include <tabula/rect.hpp>             // rect
#include <tabula/square.hpp>           // operator+, square
#include <boost/test/unit_test.hpp>    // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <cstddef>                     // size_t

using namespace tabula;
using namespace games;

BOOST_AUTO_TEST_SUITE(Bitboard)

template<embedding E>
constexpr auto single(square sq)
{
        auto set = bitboard<E>{};
        set.insert(tabula::index<E>(sq));
        return set;
}

// Stepping one square as a set lands on the square N steps reach, or on no square at all past the edge.
template<embedding E, compass D, int N>
constexpr auto steps_as_squares() noexcept
{
        for (tabula::index<E> const i : squares<E>()) {
                auto const from = static_cast<square>(i);
                auto const to   = from + (N * E.direction(D));
                auto const set  = step<D, N>(single<E>(from)) & squares<E>();
                if (E.contains(to) ? set != single<E>(to) : not set.empty()) {
                        return false;
                }
        }
        return true;
}

template<embedding E, compass D>
constexpr auto steps_along() noexcept
{
        return steps_as_squares<E, D, 1>() and steps_as_squares<E, D, 2>() and steps_as_squares<E, D, -1>() and steps_as_squares<E, D, -2>();
}

// One assertion per direction keeps each sweep within Clang's constant evaluation step limit.
template<embedding E>
constexpr auto steps_everywhere() noexcept
{
        static_assert(steps_along<E, compass::N>());
        static_assert(steps_along<E, compass::NE>());
        static_assert(steps_along<E, compass::E>());
        static_assert(steps_along<E, compass::SE>());
        return true;
}

// A ray is the fill from the first step through an empty board.
template<embedding E, compass D>
constexpr auto rays_are_fills() noexcept
{
        for (tabula::index<E> const i : squares<E>()) {
                if (ray<D>(i) != fill<D>(step<D>(single<E>(static_cast<square>(i))) & squares<E>(), squares<E>())) {
                        return false;
                }
        }
        return true;
}

template<embedding E>
constexpr auto rays_everywhere() noexcept
{
        static_assert(rays_are_fills<E, compass::NE>() and rays_are_fills<E, compass::NW>());
        static_assert(rays_are_fills<E, compass::SE>() and rays_are_fills<E, compass::SW>());
        static_assert(rays_are_fills<E, compass::N>() and rays_are_fills<E, compass::W>());
        return true;
}

BOOST_AUTO_TEST_CASE(SquaresAreTheBoardsSquares)
{
        static_assert(squares<draughts::embedded_11x10>().size() == 50 and squares<least(draughts::international, padded{.right = 1})>().size() == 50);
        static_assert(squares<embedding(stratego::classic, padded{.right = 1})>().size() == 92 and squares<chess::embedded_10x12>().size() == 64);
        for (tabula::index<draughts::embedded_11x10> const i : squares<draughts::embedded_11x10>()) {
                BOOST_CHECK(draughts::embedded_11x10.contains(static_cast<square>(i)));
        }
}

BOOST_AUTO_TEST_CASE(OneShiftStepsEveryMember)
{
        static_assert(steps_everywhere<draughts::embedded_11x10>());
        static_assert(steps_everywhere<draughts::embedded_13x10>());
        static_assert(steps_everywhere<least(draughts::international, padded{.right = 1})>());
        static_assert(steps_everywhere<chess::embedded_10x12>());
        BOOST_CHECK(true);
}

// Without padding, or with too little for the step, the step masks the squares it would wrap.
BOOST_AUTO_TEST_CASE(TheEdgeIsMaskedWhereThePaddingFallsShort)
{
        static_assert(steps_everywhere<chess::embedded_8x8>());
        static_assert(steps_everywhere<embedding(stratego::classic)>());
        static_assert(edge<chess::embedded_8x8, compass::E>() == file<chess::embedded_8x8>(7));
        static_assert(edge<draughts::embedded_11x10, compass::NE>().size() == 9);
        BOOST_CHECK(true);
}

// Two words for the largest board perft is run on, three for the boards of three kings against one.
BOOST_AUTO_TEST_CASE(BoardsPastOneWordStepAcrossTheirBlocks)
{
        constexpr auto e14 = embedding(draughts::dumm, padded{.right = 1});
        constexpr auto e23 = embedding(draughts::board{rect(23, 12)}, padded{.right = 2});
        static_assert(e14.valid_size() > 64 and e23.valid_size() > 128);
        static_assert(steps_everywhere<e14>() and steps_everywhere<e23>());
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(RaysAreFillsThroughAnEmptyBoard)
{
        static_assert(rays_everywhere<draughts::embedded_11x10>());
        static_assert(rays_everywhere<least(draughts::international, padded{.right = 1})>());
        static_assert(rays_everywhere<chess::embedded_8x8>());
        static_assert(rays_everywhere<embedding(stratego::classic, padded{.right = 1})>());
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(NearestAndFarthestFollowTheDirection)
{
        constexpr auto e    = least(draughts::international, padded{.right = 1});
        constexpr auto diag = ray<compass::NE>(tabula::index<e>(from_algebraic("a1")));
        static_assert(static_cast<square>(nearest<compass::NE>(diag)) == from_algebraic("b2"));
        static_assert(static_cast<square>(farthest<compass::NE>(diag)) == from_algebraic("j10"));
        static_assert(static_cast<square>(nearest<compass::SW>(diag)) == from_algebraic("j10"));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ZonesRanksAndFilesAreTheBoardsSquaresWithin)
{
        constexpr auto e = draughts::embedded_11x10;
        static_assert(squares<e>(rect("a10", "j10")) == rank<e>(9));
        static_assert(rank<e>(9).size() == 5 and file<e>(0).size() == 5);
        static_assert(squares<e>(rect("a1", "j4")).size() == 20);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
