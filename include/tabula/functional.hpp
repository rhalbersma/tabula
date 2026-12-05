//          Copyright Rein Halbersma 2019-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TABULA_FUNCTIONAL_HPP
#define TABULA_FUNCTIONAL_HPP

namespace tabula {

inline constexpr auto idem = [](auto arg) { return arg; };
inline constexpr auto flip = [](auto arg) { return arg.flip(); };
inline constexpr auto flop = [](auto arg) { return arg.flop(); };
inline constexpr auto swap = [](auto arg) { return arg.swap(); };

// A struct rather than a capturing lambda, so that a composite orientation is default-constructible from its type.
template<class F, class G>
struct composition
{
        F f;
        G g;

        [[nodiscard]] constexpr auto operator()(auto arg) const noexcept
        {
                return f(g(arg));
        }
};

[[nodiscard]] constexpr auto operator*(auto f, auto g) noexcept
{
        return composition<decltype(f), decltype(g)>{f, g};
}

} // namespace tabula

#endif // TABULA_FUNCTIONAL_HPP
