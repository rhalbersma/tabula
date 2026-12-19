//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/draughts.hpp>             // mertens_add_k9
#include <games/stratego.hpp>             // classic, l_attaque
#include <ludi/geom/dihedral.hpp>         // dihedral
#include <ludi/geom/labels/algebraic.hpp> // from_algebraic
#include <ludi/geom/rect.hpp>             // rect
#include <ludi/geom/region.hpp>           // apply, operator+, operator-, region
#include <boost/test/unit_test.hpp>       // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_THROW
#include <ranges>                         // iota
#include <stdexcept>                      // invalid_argument, length_error

using namespace ludi;
using namespace games;

BOOST_AUTO_TEST_SUITE(Region)

constexpr auto ten_by_ten = region(rect(10, 10));

BOOST_AUTO_TEST_CASE(EqualSquaresMakeEqualRegions)
{
        static_assert(region(rect(10, 10) - rect("c5", "d6")) == region(rect(10, 10) - "c5" - "d5" - "c6" - "d6"));
        static_assert(region(rect(10, 10) - "j10") == ten_by_ten - rect("j10"));
        static_assert(region(rect(2, 2) + rect("c1", "c2")) == region(rect(3, 2)));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(AnExpressionTakesAnyNumberOfTerms)
{
        constexpr auto chequered = region(rect(4, 4) - "b1" - "d1" - "a2" - "c2" - "b3" - "d3" - "a4" - "c4");
        static_assert(chequered.size() == 8 and chequered.bounding_rect() == rect(4, 4));
        static_assert(stratego::l_attaque.region.size() == (9 * 10) - 6);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(TheBoundsShrinkToTheSquaresThatRemain)
{
        static_assert(region(rect(10, 10) - rect("a10", "j10")).bounding_rect() == rect(10, 9));
        static_assert(draughts::mertens_add_k9.region.bounding_rect() == rect(11, 10));
        static_assert(draughts::mertens_add_k9.region.size() == 101);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(IndexAndSubscriptInvertEachOther)
{
        constexpr auto const& lakes = stratego::classic.region;
        for (auto const n : std::views::iota(0UZ, lakes.size())) {
                BOOST_CHECK(lakes.contains(lakes[n]));
                BOOST_CHECK_EQUAL(lakes.index(lakes[n]), n);
        }
        BOOST_CHECK(not lakes.contains(from_algebraic("c5")));
}

BOOST_AUTO_TEST_CASE(ACutLiesInsideAndAnAddOutside)
{
        BOOST_CHECK_THROW(static_cast<void>(region(rect(10, 10) - "k9")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(region(rect(10, 10) - "j10" - "j10")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(region(rect(10, 10) + "j10")), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(ten_by_ten - rect("j10", "k10")), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(ARegionStartsAtA1)
{
        BOOST_CHECK_THROW(static_cast<void>(region(rect("c3", "h8"))), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(region(rect(10, 10) - rect("a1", "a10"))), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(region(rect("d6", "c5"))), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(ARegionSpansAtMostTaikyokuShogiRoundedUpToWords)
{
        constexpr auto taikyoku = 36;
        static_assert(region(rect(taikyoku, taikyoku)).size() == region::max_area);
        static_assert(region(rect(64, 21)).size() == region::capacity);
        BOOST_CHECK_THROW(static_cast<void>(region(rect(taikyoku + 1, taikyoku + 1))), std::length_error);
}

constexpr auto cuts = [](auto lhs, auto rhs) -> bool { return requires { lhs - rhs; }; };

BOOST_AUTO_TEST_CASE(ANumberOrACharacterIsNoSquare)
{
        static_assert(not cuts(rect(10, 10), 5) and not cuts(ten_by_ten, 5));
        static_assert(not cuts(rect(10, 10), 'j') and not cuts(ten_by_ten, 'j'));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ARegionTurnsWithItsBounds)
{
        constexpr auto turned = apply(dihedral::rotate90, draughts::mertens_add_k9.region);
        static_assert(turned.bounding_rect() == rect(10, 11) and turned.size() == draughts::mertens_add_k9.region.size());
        static_assert(apply(dihedral::rotate270, turned) == draughts::mertens_add_k9.region);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(ARegionBuildsAtRunTimeAsAtCompileTime)
{
        auto const block = region(rect(4, 4));
        auto const cut   = region(rect(4, 4) - "d4");
        BOOST_CHECK(block - rect("d4") == cut);
        BOOST_CHECK(cut + rect("d4") == block);
        BOOST_CHECK(cut[cut.size()] == from_algebraic("e5"));
}

BOOST_AUTO_TEST_CASE(ARegionKeepsAtLeastOneSquare)
{
        BOOST_CHECK_THROW(static_cast<void>(region() - rect(1, 1)), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(region(rect(1, 1)) - rect(1, 1)), std::invalid_argument);
}

BOOST_AUTO_TEST_SUITE_END()
