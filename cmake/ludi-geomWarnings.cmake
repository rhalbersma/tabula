#          Copyright Rein Halbersma 2019-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

# The warning flags shared by the test and example trees, which are built only when ludi-geom is the top-level project.
add_library(ludi_geom_warnings INTERFACE)
option(LUDI_GEOM_WARNINGS_AS_ERRORS "Treat warnings as errors in ludi-geom tests and examples" ${PROJECT_IS_TOP_LEVEL})

# clang-cl reports CXX_COMPILER_ID Clang but only understands its MSVC-style
# driver flags, not GNU-style ones like -pedantic-errors.
if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    set(ludi_geom_is_clang_cl ON)
else()
    set(ludi_geom_is_clang_cl OFF)
endif()

set(cxx_compile_options_warnings
    $<$<CXX_COMPILER_ID:MSVC>:
        /W4
        /permissive-
    >
    $<$<CXX_COMPILER_ID:Clang>:
        -Weverything
        -Wno-unknown-warning-option         # forward compatibility for new Clang warnings
        -Wno-lifetime-safety-intra-tu-suggestions             # Clang 23 and 24-SVN; suggests [[clang::lifetimebound]] on node's accessors - not yet acted on
        -Wno-lifetime-safety-intra-tu-constructor-suggestions # ditto, for node's child constructor
        -Wno-lifetime-safety-experimental-field-origin-escape # Clang 24-SVN; node::parent() returns the pointer to the parent it was built from
        -Wno-experimental-lifetime-safety-field-origin-escape # ditto, the name trunk gave it before 2026-10-21
        -Wno-c++98-compat
        -Wno-c++98-compat-pedantic
        -Wno-c++20-extensions
        -Wno-padded
        -Wno-unsafe-buffer-usage
        -Wno-nrvo                           # constexpr IIFE table init: no runtime cost either way
        -Wno-c2y-extensions                 # triggered by Boost.Test's use of __COUNTER__
        -Wno-disabled-macro-expansion       # triggered by Boost.Test
        -Wno-global-constructors            # triggered by Boost.Test
        -Wno-used-but-marked-unused         # triggered by Boost.Test
    >
    $<$<CXX_COMPILER_ID:GNU>:
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
        -Wsign-compare
        -Wsign-conversion
        -Wsign-promo
    >
    $<$<AND:$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:GNU>>,$<NOT:$<BOOL:${ludi_geom_is_clang_cl}>>>:
        -pedantic-errors
    >
)

target_compile_options(
    ludi_geom_warnings INTERFACE
    ${cxx_compile_options_warnings}
    $<$<AND:$<BOOL:${LUDI_GEOM_WARNINGS_AS_ERRORS}>,$<CXX_COMPILER_ID:MSVC>>:/WX>
    $<$<AND:$<BOOL:${LUDI_GEOM_WARNINGS_AS_ERRORS}>,$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:GNU>>>:-Werror>
    # Pre-empts MinGW's 32-byte aligned stores to a 16-byte aligned stack, which bite the
    # moment AVX is enabled. The assembler rewrites them unaligned, so 256-bit vectors
    # survive (rhalbersma/xstd-bits#54, GCC PR target/54412, binutils 2.38+).
    $<$<AND:$<CXX_COMPILER_ID:GNU>,$<PLATFORM_ID:Windows>>:-Wa$<COMMA>-muse-unaligned-vector-move>
)
