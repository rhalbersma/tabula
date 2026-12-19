#          Copyright Rein Halbersma 2019-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

cmake_minimum_required(VERSION 3.28)
project(
    tabula
    VERSION 0.4.0
    DESCRIPTION "Board game utilities"
    # Spelled out: project() expands its arguments before it sets PROJECT_NAME, so ${PROJECT_NAME} here is empty.
    HOMEPAGE_URL "https://github.com/rhalbersma/tabula"
    LANGUAGES CXX
)

include(GNUInstallDirs)

# Keep every target created by this project in the strictly conforming C++
# dialect. This is set before any targets are created so it also covers future
# non-test targets; consumers retain control over their own targets.
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(
    ${PROJECT_NAME} INTERFACE
)
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

# No target_include_directories: the HEADERS file set below adds its base
# directory to the build interface, and install(TARGETS ... FILE_SET) adds
# the install destination to the install interface.
target_compile_features(
    ${PROJECT_NAME} INTERFACE
    cxx_std_23
)

target_sources(
    ${PROJECT_NAME} INTERFACE
    FILE_SET HEADERS
    BASE_DIRS include
    FILES
        include/tabula/board.hpp
        include/tabula/compass.hpp
        include/tabula/detail/align_up.hpp
        include/tabula/detail/board.hpp
        include/tabula/detail/compass.hpp
        include/tabula/detail/decimal.hpp
        include/tabula/detail/dihedral.hpp
        include/tabula/detail/embedding.hpp
        include/tabula/detail/expr.hpp
        include/tabula/detail/grid.hpp
        include/tabula/detail/index.hpp
        include/tabula/detail/label.hpp
        include/tabula/detail/labelled.hpp
        include/tabula/detail/labels/algebraic.hpp
        include/tabula/detail/labels/battleship.hpp
        include/tabula/detail/labels/labels.hpp
        include/tabula/detail/labels/numeric.hpp
        include/tabula/detail/labels/othello.hpp
        include/tabula/detail/labels/shogi.hpp
        include/tabula/detail/oper.hpp
        include/tabula/detail/origin.hpp
        include/tabula/detail/padded.hpp
        include/tabula/detail/played.hpp
        include/tabula/detail/ray.hpp
        include/tabula/detail/ray_bits.hpp
        include/tabula/detail/rect.hpp
        include/tabula/detail/region.hpp
        include/tabula/detail/square.hpp
        include/tabula/detail/term.hpp
        include/tabula/detail/vector.hpp
        include/tabula/dihedral.hpp
        include/tabula/embedding.hpp
        include/tabula/format.hpp
        include/tabula/game/action.hpp
        include/tabula/game/detail/action.hpp
        include/tabula/game/detail/sized_range_of.hpp
        include/tabula/game/detail/state.hpp
        include/tabula/game/detail/transition.hpp
        include/tabula/game/game.hpp
        include/tabula/game/node.hpp
        include/tabula/game/perft.hpp
        include/tabula/game/state.hpp
        include/tabula/game/transition.hpp
        include/tabula/index.hpp
        include/tabula/labelled.hpp
        include/tabula/labels.hpp
        include/tabula/labels/algebraic.hpp
        include/tabula/labels/battleship.hpp
        include/tabula/labels/labels.hpp
        include/tabula/labels/numeric.hpp
        include/tabula/labels/othello.hpp
        include/tabula/labels/shogi.hpp
        include/tabula/origin.hpp
        include/tabula/padded.hpp
        include/tabula/played.hpp
        include/tabula/ray.hpp
        include/tabula/rect.hpp
        include/tabula/region.hpp
        include/tabula/square.hpp
        include/tabula/step.hpp
        include/tabula/symmetries.hpp
        include/tabula/tuple.hpp
        include/tabula/vector.hpp
)

# Bit boards are a second target over xstd-bits, so that tabula::tabula keeps no dependency at all.
option(TABULA_BIT_BOARD "Build tabula::bit_board, the embedding's bit boards over xstd-bits" ${PROJECT_IS_TOP_LEVEL})
if(TABULA_BIT_BOARD)
    # Prefer an installed xstd-bits so install(EXPORT) can record it as a dependency; a FetchContent build tree cannot be exported.
    find_package(xstd-bits 0.2.0 CONFIG QUIET)
    if(NOT xstd-bits_FOUND)
        include(FetchContent)
        FetchContent_Declare(
            xstd-bits
            GIT_REPOSITORY https://github.com/rhalbersma/xstd-bits.git
            GIT_TAG 69e9aa6eafac331640b46b6008f0007cc36bb115 # v0.2.0
            SYSTEM
        )
        FetchContent_MakeAvailable(xstd-bits)
    endif()

    add_library(${PROJECT_NAME}_bit_board INTERFACE)
    add_library(${PROJECT_NAME}::bit_board ALIAS ${PROJECT_NAME}_bit_board)
    set_target_properties(${PROJECT_NAME}_bit_board PROPERTIES EXPORT_NAME bit_board)
    target_link_libraries(
        ${PROJECT_NAME}_bit_board INTERFACE
        ${PROJECT_NAME}
        xstd::bits
    )
    target_sources(
        ${PROJECT_NAME}_bit_board INTERFACE
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            include/tabula/bit_board.hpp
            include/tabula/detail/bit_board.hpp
    )
endif()

# Tests and examples (and their Boost.Test dependency) only exist when
# tabula itself is being developed. Consumers vendoring this directory via
# add_subdirectory or FetchContent get just the header-only target, with no
# BUILD_TESTING workaround required on their side.
if(PROJECT_IS_TOP_LEVEL)
    include(CTest)
    if(BUILD_TESTING)
        include(cmake/tabulaWarnings.cmake)
        add_subdirectory(test)
        add_subdirectory(example)
    endif()
endif()

install(
    TARGETS ${PROJECT_NAME}
    EXPORT ${PROJECT_NAME}Targets
    FILE_SET HEADERS
)
install(
    EXPORT ${PROJECT_NAME}Targets
    NAMESPACE ${PROJECT_NAME}::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

if(TABULA_BIT_BOARD)
    install(
        TARGETS ${PROJECT_NAME}_bit_board
        EXPORT ${PROJECT_NAME}BitBoardTargets
        FILE_SET HEADERS
    )
    install(
        EXPORT ${PROJECT_NAME}BitBoardTargets
        NAMESPACE ${PROJECT_NAME}::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
    )
endif()

# Package config + version files, so consumers can locate the installed
# package with find_package(tabula CONFIG). ARCH_INDEPENDENT because a
# header-only library has no architecture-specific binaries.
include(CMakePackageConfigHelpers)
configure_package_config_file(
    cmake/${PROJECT_NAME}Config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    COMPATIBILITY SameMinorVersion
    ARCH_INDEPENDENT
)
install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)
