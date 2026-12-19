//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <games/draughts.hpp>             // nano
#include <ludi/geom/detail/label.hpp>     // is_label_spec, label
#include <ludi/geom/labels/algebraic.hpp> // from_algebraic
#include <boost/test/unit_test.hpp>       // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_THROW
#include <format>                         // format_error

using namespace ludi;
using namespace games;

BOOST_AUTO_TEST_SUITE(Label)

BOOST_AUTO_TEST_CASE(EveryLabelSpecNamesALabel)
{
        for (auto const spec : {'a', 'b', 'd', 'o', 's'}) {
                BOOST_CHECK(detail::is_label_spec(spec));
                BOOST_CHECK(not detail::label(draughts::nano, from_algebraic("a1"), spec).empty());
        }
}

BOOST_AUTO_TEST_CASE(ALetterOutsideTheLabelsIsNoSpec)
{
        BOOST_CHECK(not detail::is_label_spec('n'));
        BOOST_CHECK_THROW(static_cast<void>(detail::label(draughts::nano, from_algebraic("a1"), 'n')), std::format_error);
}

BOOST_AUTO_TEST_SUITE_END()
