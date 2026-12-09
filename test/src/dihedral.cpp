//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <tabula/dihedral.hpp>      // apply, dihedral, inverse, operator*, transposes
#include <tabula/origin.hpp>        // origin, to_dihedral
#include <tabula/rect.hpp>          // rect
#include <tabula/square.hpp>        // square
#include <boost/test/unit_test.hpp> // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK
#include <array>                    // array
#include <ranges>                   // iota

using namespace tabula;

BOOST_AUTO_TEST_SUITE(Dihedral)

constexpr auto d8 = std::array{dihedral::identity, dihedral::rotate90, dihedral::rotate180, dihedral::rotate270, dihedral::mirror_diagonal, dihedral::mirror_vertical, dihedral::mirror_antidiagonal, dihedral::mirror_horizontal};

BOOST_AUTO_TEST_CASE(TheEightSymmetriesFormAGroup)
{
        for (auto const a : d8) {
                BOOST_CHECK(a * dihedral::identity == a and dihedral::identity * a == a);
                BOOST_CHECK(a * inverse(a) == dihedral::identity);
                for (auto const b : d8) {
                        for (auto const c : d8) {
                                BOOST_CHECK((a * b) * c == a * (b * c));
                        }
                }
        }
}

BOOST_AUTO_TEST_CASE(TheRotationsAreTheMirrorsComposed)
{
        static_assert(dihedral::mirror_diagonal * dihedral::mirror_vertical == dihedral::rotate90);
        static_assert(dihedral::mirror_horizontal * dihedral::mirror_vertical == dihedral::rotate180);
        static_assert(dihedral::mirror_diagonal * dihedral::mirror_horizontal == dihedral::rotate270);
        static_assert(dihedral::rotate90 * dihedral::rotate90 == dihedral::rotate180);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ASquareReturnsUnderTheInverse)
{
        constexpr auto board = rect(10, 8);
        for (auto const d : d8) {
                auto const image = apply(d, board);
                BOOST_CHECK_EQUAL(image.width(), transposes(d) ? board.height() : board.width());
                for (auto const n : std::views::iota(0UZ, board.size())) {
                        auto const sq = apply(d, board, board[n]);
                        BOOST_CHECK(image.contains(sq));
                        BOOST_CHECK(apply(inverse(d), image, sq) == board[n]);
                }
        }
}

BOOST_AUTO_TEST_CASE(EachOriginMovesToTheBottomLeft)
{
        constexpr auto board = rect(10, 10);
        static_assert(apply(to_dihedral(origin::bottom_left), board, square{.file = 0, .rank = 0}) == square{.file = 0, .rank = 0});
        static_assert(apply(to_dihedral(origin::bottom_right), board, square{.file = 9, .rank = 0}) == square{.file = 0, .rank = 0});
        static_assert(apply(to_dihedral(origin::top_left), board, square{.file = 0, .rank = 9}) == square{.file = 0, .rank = 0});
        static_assert(apply(to_dihedral(origin::top_right), board, square{.file = 9, .rank = 9}) == square{.file = 0, .rank = 0});
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
