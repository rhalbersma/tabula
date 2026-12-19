//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/chess.hpp>                // capablanca, embedded_10x12, embedded_16x16, embedded_16x8, embedded_8x8, standard
#include <games/connect_four.hpp>         // embedded_7x7, standard
#include <games/draughts.hpp>             // board, embedded_11x10, embedded_13x10, international, italian, mertens_add_k9, mertens_cut_j10, turkish
#include <games/stratego.hpp>             // classic, l_attaque
#include <ludi/geom/compass.hpp>          // compass
#include <ludi/geom/detail/grid.hpp>      // apply, grid
#include <ludi/geom/dihedral.hpp>         // dihedral, transposes
#include <ludi/geom/embedding.hpp>        // embedding, least
#include <ludi/geom/labels/algebraic.hpp> // from_algebraic
#include <ludi/geom/padded.hpp>           // padded
#include <ludi/geom/rect.hpp>             // rect
#include <ludi/geom/square.hpp>           // operator+, square
#include <boost/test/unit_test.hpp>       // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_CHECK_NO_THROW, BOOST_CHECK_THROW
#include <algorithm>                      // all_of, none_of
#include <array>                          // array
#include <cstddef>                        // ptrdiff_t, size_t
#include <cstdint>                        // uint64_t
#include <limits>                         // numeric_limits
#include <ranges>                         // iota
#include <stdexcept>                      // invalid_argument, out_of_range

using namespace ludi;
using namespace games;

BOOST_AUTO_TEST_SUITE(Embedding)

constexpr auto draughts_12x10 = draughts::board{rect(12, 10)};
constexpr auto draughts_10x12 = draughts::board{rect(10, 12)};

constexpr auto d8 = std::array{dihedral::identity, dihedral::rotate90, dihedral::rotate180, dihedral::rotate270, dihedral::mirror_diagonal, dihedral::mirror_vertical, dihedral::mirror_antidiagonal, dihedral::mirror_horizontal};

// The valid size of the board turned by d, which the least orientation never exceeds; none where the strides differ.
constexpr auto valid_size(auto const& b, padded pad, dihedral d)
{
        auto const grid = apply(d, detail::grid{.rect = b.region.bounding_rect(), .played = b.played});
        if (not embedding::has_uniform_strides(grid.rect.width() + pad.left + pad.right, grid.played)) {
                return std::numeric_limits<std::size_t>::max();
        }
        return embedding(b.region, b.played, pad, d).valid_size();
}

constexpr auto is_minimal(auto const& b, padded pad)
{
        auto const chosen = least(b, pad).valid_size();
        return std::ranges::none_of(d8, [&](dihedral d) -> bool { return valid_size(b, pad, d) < chosen; });
}

// Every square and every index round-trip, and contains agrees with the region and the colour played.
constexpr auto round_trips(embedding const& e)
{
        auto const bounds = e.region.bounding_rect();
        for (auto const n : std::views::iota(0UZ, bounds.size())) {
                if (auto const sq = bounds[n]; e.contains(sq) and (e[e[sq]] != sq or not e.contains(e[sq]))) {
                        return false;
                }
        }
        return std::ranges::all_of(std::views::iota(0UZ, e.size()), [&](std::size_t i) noexcept -> bool { return e[e[i]] == i and e.contains(i) == e.contains(e[i]); });
}

BOOST_AUTO_TEST_CASE(TheBoardKeepsItsOwnOrientation)
{
        constexpr auto e = draughts::embedded_11x10;
        static_assert(e.orientation == dihedral::identity);
        static_assert(e[from_algebraic("a1")] == 0 and e[from_algebraic("c1")] == 1 and e[from_algebraic("b2")] == 6);
        static_assert(e.valid_size() == 55);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(LeastMinimizesTheValidSize)
{
        static_assert(is_minimal(draughts_12x10, padded{.right = 1}) and is_minimal(draughts_10x12, padded{.right = 1}));
        static_assert(is_minimal(draughts::international, padded{.right = 1}) and is_minimal(draughts::italian, padded{.right = 1}));
        static_assert(is_minimal(draughts::mertens_add_k9, padded{.right = 1}) and is_minimal(draughts::international, draughts::embedded_13x10.padded));
        static_assert(is_minimal(stratego::classic, padded{.right = 1}) and is_minimal(stratego::l_attaque, padded{.right = 1}));
        static_assert(is_minimal(chess::standard, chess::embedded_16x8.padded) and is_minimal(chess::capablanca, chess::embedded_10x12.padded));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(TwelveByTenDraughtsFitsSixtyFourBits)
{
        constexpr auto word = static_cast<std::size_t>(std::numeric_limits<std::uint64_t>::digits);
        static_assert(least(draughts_12x10, padded{.right = 1}).valid_size() == word and least(draughts_10x12, padded{.right = 1}).valid_size() == word);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(TenByTwelveDraughtsTransposesOnlyToFit)
{
        static_assert(not transposes(least(draughts_12x10, padded{.right = 1}).orientation));
        static_assert(transposes(least(draughts_10x12, padded{.right = 1}).orientation));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(LeastSavesABitOnInternationalDraughts)
{
        constexpr auto e = least(draughts::international, padded{.right = 1});
        static_assert(e.valid_size() == 54);
        static_assert(e[from_algebraic("b10")] == 0 and e[from_algebraic("a1")] == 49 and e[from_algebraic("i1")] == 53);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(TiesKeepTheBoardAsItLies)
{
        static_assert(least(draughts::mertens_cut_j10, padded{.right = 1}).orientation == dihedral::identity);
        static_assert(least(draughts::turkish, padded{.right = 1}).orientation == dihedral::identity);
        static_assert(least(stratego::classic, padded{.right = 1}).orientation == dihedral::identity);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(OneBoardHasAnEmbeddingPerPadding)
{
        static_assert(draughts::embedded_13x10 != draughts::embedded_11x10);
        static_assert(chess::embedded_8x8.size() == 64 and chess::embedded_16x8.size() == 128);
        static_assert(chess::embedded_10x12.size() == 120 and chess::embedded_16x16.size() == 256);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(AChequerRejectsAnEvenPaddedWidth)
{
        BOOST_CHECK_THROW(static_cast<void>(embedding(draughts::international)), std::invalid_argument);
        BOOST_CHECK_THROW(static_cast<void>(embedding(draughts::international, padded{.right = 2})), std::invalid_argument);
        BOOST_CHECK_NO_THROW(static_cast<void>(embedding(draughts::turkish)));
        BOOST_CHECK_THROW(static_cast<void>(least(draughts::international, padded{.right = 2})), std::invalid_argument);
}

// An even padded width transposes the board where that keeps every rank's strides the same.
BOOST_AUTO_TEST_CASE(AnEvenPaddedWidthTransposesTheBoard)
{
        static_assert(transposes(least(draughts::mertens_add_k9, padded{.right = 1}).orientation));
        static_assert(not transposes(least(draughts::mertens_add_k9, padded{.right = 2}).orientation));
        static_assert(least(draughts::mertens_add_k9, padded{.right = 1}).valid_size() == 56);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(SquaresAndIndicesRoundTrip)
{
        static_assert(round_trips(draughts::embedded_11x10) and round_trips(draughts::embedded_13x10));
        static_assert(round_trips(least(draughts::international, padded{.right = 1})) and round_trips(least(draughts_10x12, padded{.right = 1})));
        static_assert(round_trips(embedding(draughts::italian, padded{.right = 1})) and round_trips(least(draughts::mertens_add_k9, padded{.right = 1})));
        static_assert(round_trips(chess::embedded_10x12) and round_trips(chess::embedded_16x8));
        static_assert(round_trips(embedding(stratego::classic, padded{.right = 1})));
        BOOST_CHECK(round_trips(chess::embedded_10x12) and round_trips(least(draughts_10x12, padded{.right = 1})));
        BOOST_CHECK(round_trips(draughts::embedded_11x10) and round_trips(least(draughts::mertens_add_k9, padded{.right = 1})));
}

// Tromp's numbering climbs a column by one and crosses by seven, where least would keep the ranks as rows.
BOOST_AUTO_TEST_CASE(ConnectFourStacksItsColumnsAsTrompDoes)
{
        constexpr auto e = connect_four::embedded_7x7;
        static_assert(e[from_algebraic("a1")] == 0 and e[from_algebraic("a6")] == 5 and e[from_algebraic("b1")] == 7 and e[from_algebraic("g6")] == 47);
        static_assert(e.stride(compass::N) == 1 and e.stride(compass::E) == 7 and e.stride(compass::NE) == 8 and e.stride(compass::SE) == 6);
        static_assert(e[6UZ] == from_algebraic("a7") and not e.contains(6UZ) and not e.contains(48UZ));
        static_assert(round_trips(e) and e.valid_size() == 48);
        static_assert(not transposes(least(connect_four::standard, padded{.right = 1}).orientation));
        BOOST_CHECK(true);
}

// A lake has an index and coordinates, like padding, and is no square of the board.
BOOST_AUTO_TEST_CASE(ALakeIsAPlaceButNoSquare)
{
        constexpr auto e    = embedding(stratego::classic, padded{.right = 1});
        constexpr auto lake = from_algebraic("c5");
        static_assert(e[e[lake]] == lake and not e.contains(lake) and not e.contains(e[lake]));
        BOOST_CHECK_EQUAL(e.at(lake), e[lake]);
}

BOOST_AUTO_TEST_CASE(PaddingLiesJustOffTheBoard)
{
        constexpr auto e = chess::embedded_10x12;
        static_assert(e[0UZ] == square{.file = -1, .rank = -2});
        static_assert(e[e.size() - 1] == square{.file = 8, .rank = 9});
        static_assert(not e.contains(0UZ) and e.contains(e[from_algebraic("a1")]));
        BOOST_CHECK(true);
}

// On a chequer a square of the colour not played has no index, and at says so.
BOOST_AUTO_TEST_CASE(AtChecksWhatOperatorBracketsAssumes)
{
        constexpr auto e = draughts::embedded_11x10;
        BOOST_CHECK_THROW(static_cast<void>(e.at(from_algebraic("a2"))), std::out_of_range);
        BOOST_CHECK_THROW(static_cast<void>(e.at(square{.file = 11, .rank = 0})), std::out_of_range);
        BOOST_CHECK_THROW(static_cast<void>(e.at(square{.file = -1, .rank = 0})), std::out_of_range);
        BOOST_CHECK_THROW(static_cast<void>(e.at(square{.file = 0, .rank = -1})), std::out_of_range);
        BOOST_CHECK_THROW(static_cast<void>(e.at(square{.file = 0, .rank = 10})), std::out_of_range);
        BOOST_CHECK_THROW(static_cast<void>(e.at(e.size())), std::out_of_range);
}

BOOST_AUTO_TEST_CASE(AtAgreesWithOperatorBracketsWhereBothAnswer)
{
        constexpr auto e = draughts::embedded_11x10;
        BOOST_CHECK_EQUAL(e.at(from_algebraic("b2")), e[from_algebraic("b2")]);
        BOOST_CHECK(e.at(e.size() - 1) == e[e.size() - 1]);
        BOOST_CHECK_EQUAL(chess::embedded_8x8.at(from_algebraic("h8")), 63);
        BOOST_CHECK(not e.contains(from_algebraic("a2")) and not e.contains(e.size()));
}

BOOST_AUTO_TEST_CASE(OppositeDirectionsHaveOppositeStrides)
{
        for (auto const& e : {chess::embedded_8x8, chess::embedded_10x12, draughts::embedded_11x10, least(draughts_10x12, padded{.right = 1})}) {
                for (auto const d : std::views::iota(0UZ, 4UZ)) {
                        BOOST_CHECK(e.directions()[d] == -e.directions()[d + 4]);
                        BOOST_CHECK_EQUAL(e.strides()[d], -e.strides()[d + 4]);
                }
        }
}

// A stride moves an index as the board's direction moves its square, whichever orientation the indices take.
BOOST_AUTO_TEST_CASE(StridesAnswerInTheBoardsFrame)
{
        for (auto const& e : {draughts::embedded_11x10, least(draughts::international, padded{.right = 1}), least(draughts_10x12, padded{.right = 1}), chess::embedded_10x12, connect_four::embedded_7x7}) {
                auto const bounds = e.region.bounding_rect();
                for (auto const n : std::views::iota(0UZ, bounds.size())) {
                        auto const sq = bounds[n];
                        for (auto const c : {compass::N, compass::NE, compass::E, compass::SE, compass::S, compass::SW, compass::W, compass::NW}) {
                                if (auto const to = sq + e.direction(c); e.contains(sq) and e.contains(to)) {
                                        BOOST_CHECK_EQUAL(static_cast<std::ptrdiff_t>(e[to]) - static_cast<std::ptrdiff_t>(e[sq]), e.stride(c));
                                }
                        }
                }
        }
}

BOOST_AUTO_TEST_SUITE_END()
