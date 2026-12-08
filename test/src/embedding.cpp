//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/chess.hpp>             // capablanca, embedded_10x12, embedded_16x16, embedded_16x8, embedded_8x8, standard
#include <games/draughts.hpp>          // board, checkers, embedded_11x10, embedded_13x10, international, italian, mertens_add_k9, mertens_cut_j10, portuguese, russian, turkish
#include <games/stratego.hpp>          // classic, l_attaque
#include <tabula/board.hpp>            // at, size
#include <tabula/detail/grid.hpp>      // apply, grid
#include <tabula/dihedral.hpp>         // apply, dihedral, transposes
#include <tabula/embedding.hpp>        // embedding, from_embedded, orientation, to_embedded
#include <tabula/labels/algebraic.hpp> // from_algebraic
#include <tabula/padded.hpp>           // padded
#include <tabula/played.hpp>           // played
#include <tabula/rect.hpp>             // rect
#include <tabula/region.hpp>           // apply
#include <boost/test/unit_test.hpp>    // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_CHECK_NO_THROW, BOOST_CHECK_THROW
#include <array>                       // array
#include <cstdint>                     // uint64_t
#include <limits>                      // numeric_limits
#include <ranges>                      // iota
#include <stdexcept>                   // invalid_argument

using namespace tabula;
using namespace games;

BOOST_AUTO_TEST_SUITE(Embedding)

constexpr auto draughts_12x10 = draughts::board{rect(12, 10)};
constexpr auto draughts_10x12 = draughts::board{rect(10, 12)};

constexpr auto d8 = std::array{dihedral::identity, dihedral::rotate90, dihedral::rotate180, dihedral::rotate270, dihedral::mirror_diagonal, dihedral::mirror_vertical, dihedral::mirror_antidiagonal, dihedral::mirror_horizontal};

// The valid size of the board turned by d, which the chosen orientation never exceeds; none where the strides differ.
constexpr auto valid_size(auto const& b, padded pad, dihedral d) noexcept
{
        auto const grid = apply(d, detail::grid{.rect = b.region.bounding_rect(), .played = b.played});
        if (not embedding::has_uniform_strides(grid.rect.width(), grid.played, pad)) {
                return std::numeric_limits<std::size_t>::max();
        }
        return embedding(apply(d, b.region), grid.played, pad).valid_size();
}

constexpr auto is_minimal(auto const& b, padded pad) noexcept
{
        auto const chosen = embedding(b, pad).valid_size();
        for (auto const d : d8) {
                if (valid_size(b, pad, d) < chosen) {
                        return false;
                }
        }
        return true;
}

BOOST_AUTO_TEST_CASE(TheOrientationMinimizesTheValidSize)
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
        static_assert(embedding(draughts_12x10, padded{.right = 1}).valid_size() == word and embedding(draughts_10x12, padded{.right = 1}).valid_size() == word);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(TenByTwelveDraughtsTransposesOnlyToFit)
{
        static_assert(not transposes(orientation(draughts_12x10, padded{.right = 1})));
        static_assert(transposes(orientation(draughts_10x12, padded{.right = 1})));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(InternationalDraughtsEmbedsFromTheTopLeft)
{
        constexpr auto& b  = draughts::international;
        constexpr auto pad = padded{.right = 1};
        static_assert(embedding(b, pad).valid_size() == 54);
        static_assert(to_embedded(b, from_algebraic("b10"), pad) == 0);
        static_assert(to_embedded(b, from_algebraic("a1"), pad) == 49);
        static_assert(to_embedded(b, from_algebraic("i1"), pad) == 53);
        BOOST_CHECK(true);
}

// The game's origin breaks no tie, so that boards numbered from different corners still share their bits.
BOOST_AUTO_TEST_CASE(TiesKeepTheBoardAsItLies)
{
        static_assert(orientation(draughts::mertens_cut_j10, padded{.right = 1}) == dihedral::identity);
        static_assert(to_embedded(draughts::mertens_cut_j10, from_algebraic("a1"), padded{.right = 1}) == 0);
        static_assert(to_embedded(draughts::turkish, from_algebraic("a1"), padded{.right = 1}) == 0);
        static_assert(to_embedded(stratego::classic, from_algebraic("a1"), padded{.right = 1}) == 0);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(EveryEightByEightChequerSharesOneEmbedding)
{
        constexpr auto pad    = padded{.right = 1};
        constexpr auto shared = embedding(draughts::checkers, pad);
        static_assert(embedding(draughts::italian, pad) == shared and embedding(draughts::portuguese, pad) == shared and embedding(draughts::russian, pad) == shared);
        static_assert(embedding(draughts::turkish, pad) != shared);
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
}

// An even padded width transposes the board where that keeps every rank's strides the same.
BOOST_AUTO_TEST_CASE(AnEvenPaddedWidthTransposesTheBoard)
{
        static_assert(transposes(orientation(draughts::mertens_add_k9, padded{.right = 1})));
        static_assert(not transposes(orientation(draughts::mertens_add_k9, padded{.right = 2})));
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(LakesTurnWithTheBoard)
{
        static_assert(embedding(draughts::mertens_add_k9, padded{.right = 1}).valid_size() == 56);
        BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(EmbeddedBitsRoundTrip)
{
        for (auto const& b : {draughts_12x10, draughts_10x12, draughts::international, draughts::italian, draughts::mertens_add_k9}) {
                for (auto const n : std::views::iota(0UZ, size(b))) {
                        BOOST_CHECK(from_embedded(b, to_embedded(b, at(b, n), padded{.right = 1}), padded{.right = 1}) == at(b, n));
                }
        }
        for (auto const n : std::views::iota(0UZ, size(stratego::classic))) {
                BOOST_CHECK(from_embedded(stratego::classic, to_embedded(stratego::classic, at(stratego::classic, n), padded{.right = 1}), padded{.right = 1}) == at(stratego::classic, n));
        }
}

BOOST_AUTO_TEST_CASE(OppositeDirectionsHaveOppositeStrides)
{
        for (auto const& e : {chess::embedded_8x8, chess::embedded_10x12, draughts::embedded_11x10, embedding(draughts_10x12, padded{.right = 1})}) {
                for (auto const d : std::views::iota(0UZ, 4UZ)) {
                        BOOST_CHECK(e.directions()[d] == -e.directions()[d + 4]);
                        BOOST_CHECK_EQUAL(e.strides()[d], -e.strides()[d + 4]);
                }
        }
}

BOOST_AUTO_TEST_SUITE_END()
