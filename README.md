# Board game utilities

[![Project Status: WIP](https://www.repostatus.org/badges/latest/wip.svg)](https://www.repostatus.org/#wip)
[![Language](https://img.shields.io/badge/language-C++-blue.svg)](https://isocpp.org/)
[![Standard](https://img.shields.io/badge/c%2B%2B-23-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B#Standardization)
[![License](https://img.shields.io/badge/license-Boost-blue.svg)](https://opensource.org/licenses/BSL-1.0)
[![GCC](https://github.com/rhalbersma/ludi-geom/actions/workflows/gcc.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/gcc.yml)
[![MinGW](https://github.com/rhalbersma/ludi-geom/actions/workflows/mingw.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/mingw.yml)
[![Clang](https://github.com/rhalbersma/ludi-geom/actions/workflows/clang.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/clang.yml)
[![Clang-libc++](https://github.com/rhalbersma/ludi-geom/actions/workflows/clang-libc%2B%2B.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/clang-libc%2B%2B.yml)
[![Apple Clang](https://github.com/rhalbersma/ludi-geom/actions/workflows/apple-clang.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/apple-clang.yml)
[![Clang-CL](https://github.com/rhalbersma/ludi-geom/actions/workflows/clang-cl.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/clang-cl.yml)
[![MSVC](https://github.com/rhalbersma/ludi-geom/actions/workflows/msvc.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/msvc.yml)
[![Coverage](https://codecov.io/gh/rhalbersma/ludi-geom/branch/main/graph/badge.svg)](https://codecov.io/gh/rhalbersma/ludi-geom)
[![OpenSSF Scorecard](https://api.scorecard.dev/projects/github.com/rhalbersma/ludi-geom/badge)](https://scorecard.dev/viewer/?uri=github.com/rhalbersma/ludi-geom)

ludi-geom is a header-only C++23 library for representing board-game grids, squares, and board embeddings. It aims to provide portable, compile-time building blocks for board representations: a board is a value, such as a 10x10 draughts board less one square or a Stratego board with its lakes cut out, and its tables follow from that value, without requiring experimental language features. An embedding lays the board's grid out on a line of indices with padding, so that every step on the board is one constant stride and every step off it lands on padding, never on another square ([doc/representations.md](doc/representations.md#3-embeddings)).

## Using ludi-geom

ludi-geom is consumed through [CMake](https://cmake.org/), which is the build system it supports: it exports a `ludi::geom` interface target, ships a package config for `find_package`, and needs CMake 3.28 or later. All three integration paths below hand you that same target.

ludi-geom isn't published to a package registry, so the default way to add it is `FetchContent`, which needs no separate install step:

```cmake
include(FetchContent)
FetchContent_Declare(
    ludi-geom
    GIT_REPOSITORY https://github.com/rhalbersma/ludi-geom.git
    GIT_TAG v0.4.0 # The newest release; main carries what has merged since.
)
FetchContent_MakeAvailable(ludi-geom)
target_link_libraries(my_target PRIVATE ludi::geom)
```

If you've already installed ludi-geom yourself (e.g. `cmake --install`, or your own package manager integration), use `find_package` instead:

```cmake
find_package(ludi-geom 0.4.0 CONFIG REQUIRED)
target_link_libraries(my_target PRIVATE ludi::geom)
```

If you vendor the source directly (e.g. a git submodule), use `add_subdirectory` (ludi-geom's own tests, and the dependencies they need, are only built when ludi-geom is the top-level project, so nothing needs to be disabled):

```cmake
add_subdirectory(external/ludi-geom)
target_link_libraries(my_target PRIVATE ludi::geom)
```

The target publishes the public headers and requires C++23. You can include individual headers directly, such as `<ludi/geom/board.hpp>` or `<ludi/geom/region.hpp>`.

Bit boards come in a second target, `ludi::bit_board`, which adds `<ludi/geom/bit_board.hpp>` and brings in [xstd-bits](https://github.com/rhalbersma/xstd-bits). A consumer turns it on with `-DLUDI_GEOM_BIT_BOARD=ON`, or sets `LUDI_GEOM_BIT_BOARD` before `FetchContent_MakeAvailable`; it is on by default only when ludi-geom is the top-level project.

Game-independent search builds on `<ludi/geom/game/state.hpp>`, `<ludi/geom/game/action.hpp>`, `<ludi/geom/game/transition.hpp>` and `<ludi/geom/game/game.hpp>`: the concepts `state`, `action`, `transition` and `game`, which an engine's own types model, with `<ludi/geom/game/node.hpp>` for search trees and `<ludi/geom/game/perft.hpp>` for counting them. These headers are in `ludi::geom` and depend on nothing but the standard library ([doc/representations.md](doc/representations.md#2-layers-and-dependencies)).

None of this needs ludi-geom's own test suite, which only matters when working on the library itself; see [CONTRIBUTING.md](CONTRIBUTING.md) for how to build and run it.

## Requirements

Using ludi-geom requires a conforming [C++23](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2023/n4950.pdf) compiler and CMake 3.28 or later. Beyond those, nothing: the library is header-only, depends on no third-party code, and links against nothing, so adding it to a project adds no transitive requirements of its own. The optional `ludi::bit_board` target is the one exception, and depends on xstd-bits. It is expected to work with any compiler that implements the C++23 features it uses.

Running ludi-geom's own test suite does have dependencies, which consumers never build. They are listed in [CONTRIBUTING.md](CONTRIBUTING.md).

### Continuously tested toolchains

ludi-geom is continuously tested with the following conforming C++23 compilers, against all three mainstream standard libraries (libstdc++, the MSVC STL, and libc++). Following the model of [apt.llvm.org](https://apt.llvm.org/), which publishes its packages for a stable, a qualification and a development branch, we track the same three channels for every compiler: the established release, the newest release still being qualified, and the current development branch. Every leg in the table below is required, including every `Development` entry - a break there fails CI the same as a break on a stable release does.

<!-- cpp-ci: begin of what renders from .github/cpp-ci.toml -->

| Platform | Compiler | Standard Library | Stable | Qualification | Development | Status |
| :------- | :------- | :--------------- | :----- | :------------ | :---------- | :----- |
| Linux | GCC | libstdc++ | 15 | 16 | 17-SVN | [![GCC](https://github.com/rhalbersma/ludi-geom/actions/workflows/gcc.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/gcc.yml) |
| Windows | MinGW | libstdc++ | 15 | 16 | — | [![MinGW](https://github.com/rhalbersma/ludi-geom/actions/workflows/mingw.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/mingw.yml) |
| Linux | Clang | libstdc++ | 22 (libstdc++ 15) | 23 (libstdc++ 16) | 24-SVN (libstdc++ 17-SVN) | [![Clang](https://github.com/rhalbersma/ludi-geom/actions/workflows/clang.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/clang.yml) |
| Linux | Clang | libc++ | 22 | 23 | 24-SVN | [![Clang libc++](https://github.com/rhalbersma/ludi-geom/actions/workflows/clang-libc%2B%2B.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/clang-libc%2B%2B.yml) |
| macOS | Apple Clang | libc++ | 17.0.0 (Xcode 16.4) | 21.0.0 (Xcode 26.6) | — | [![Apple Clang](https://github.com/rhalbersma/ludi-geom/actions/workflows/apple-clang.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/apple-clang.yml) |
| Windows | Clang-CL | MSVC | 19.1.5 (VS 2022) | 20.1.8 (VS 2026) | 20.1.8 (VS 2026-Preview) | [![Clang-CL](https://github.com/rhalbersma/ludi-geom/actions/workflows/clang-cl.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/clang-cl.yml) |
| Windows | MSVC | MSVC | 2022 | 2026 | 2026-Preview | [![MSVC](https://github.com/rhalbersma/ludi-geom/actions/workflows/msvc.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/msvc.yml) |

Beyond the three rungs, each of these targets builds with one toolchain release and runs the tests where the target runs:

| Target | Compiler | Standard Library | Release | Tests run under | Status |
| :----- | :------- | :--------------- | :------ | :-------------- | :----- |
| s390x | GCC | libstdc++ | 15 | `qemu-s390x` | [![s390x](https://github.com/rhalbersma/ludi-geom/actions/workflows/s390x.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/s390x.yml) |
| WebAssembly | Emscripten | libc++ | 6.0.12 | node | [![Emscripten](https://github.com/rhalbersma/ludi-geom/actions/workflows/emscripten.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/emscripten.yml) |
| Android | Clang | libc++ | NDK r30 | API 35, 36, 37, under `qemu-aarch64` | [![Android](https://github.com/rhalbersma/ludi-geom/actions/workflows/android.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/android.yml) |
| iOS | Apple Clang | libc++ | Xcode 26.3, 26.6, 27 | iOS 18, 26, 27, in the Simulator | [![iOS](https://github.com/rhalbersma/ludi-geom/actions/workflows/ios.yml/badge.svg)](https://github.com/rhalbersma/ludi-geom/actions/workflows/ios.yml) |

<!-- cpp-ci: end of what renders from .github/cpp-ci.toml -->

The Clang workflows name their apt.llvm.org suite directly - a versioned `llvm-toolchain-<codename>-<version>` for stable and qualification, the unversioned `llvm-toolchain-<codename>` for development - rather than letting `llvm.sh` derive it. That script resolves a version through a hardcoded table which lags LLVM's annual rollover, so in the weeks around a release it can neither be asked for the new development version nor find the previous one in the unversioned suite it resolves to.

`Apple Clang` has no `Development` entry because Apple doesn't publish Apple Clang dev snapshots the way LLVM does; that leg tests the latest stable Xcode release from each of the two supported series.

## Acknowledgments

Special thanks to Fabien Letouzey for a very fruitful exchange of ideas.

## License

<pre>
         Copyright Rein Halbersma 2019-2026.
Distributed under the <a href="http://www.boost.org/users/license.html">Boost Software License, Version 1.0</a>.
   (See accompanying file LICENSE_1_0.txt or copy at
         <a href="http://www.boost.org/LICENSE_1_0.txt">http://www.boost.org/LICENSE_1_0.txt</a>)
</pre>
