#          Copyright Rein Halbersma 2019-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

cmake_minimum_required(VERSION 3.28)
project(
    ludi-geom
    VERSION 0.4.0
    DESCRIPTION "Board game utilities"
    # Spelled out: project() expands its arguments before it sets PROJECT_NAME, so ${PROJECT_NAME} here is empty.
    HOMEPAGE_URL "https://github.com/rhalbersma/ludi-geom"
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
# Consumed as ludi::geom: the package keeps the repository's name (find_package(ludi-geom)) while the target is a component of one umbrella namespace, as xstd::bits sits beside xstd::ints. The alias spells what EXPORT_NAME exports, so add_subdirectory and find_package consumers name it alike.
set_target_properties(${PROJECT_NAME} PROPERTIES EXPORT_NAME geom)
add_library(ludi::geom ALIAS ${PROJECT_NAME})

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
        include/ludi/geom/board.hpp
        include/ludi/geom/compass.hpp
        include/ludi/geom/detail/align_up.hpp
        include/ludi/geom/detail/board.hpp
        include/ludi/geom/detail/compass.hpp
        include/ludi/geom/detail/decimal.hpp
        include/ludi/geom/detail/dihedral.hpp
        include/ludi/geom/detail/embedding.hpp
        include/ludi/geom/detail/expr.hpp
        include/ludi/geom/detail/grid.hpp
        include/ludi/geom/detail/index.hpp
        include/ludi/geom/detail/label.hpp
        include/ludi/geom/detail/labelled.hpp
        include/ludi/geom/detail/labels/algebraic.hpp
        include/ludi/geom/detail/labels/battleship.hpp
        include/ludi/geom/detail/labels/labels.hpp
        include/ludi/geom/detail/labels/numeric.hpp
        include/ludi/geom/detail/labels/othello.hpp
        include/ludi/geom/detail/labels/shogi.hpp
        include/ludi/geom/detail/oper.hpp
        include/ludi/geom/detail/origin.hpp
        include/ludi/geom/detail/padded.hpp
        include/ludi/geom/detail/played.hpp
        include/ludi/geom/detail/ray.hpp
        include/ludi/geom/detail/ray_bits.hpp
        include/ludi/geom/detail/rect.hpp
        include/ludi/geom/detail/region.hpp
        include/ludi/geom/detail/square.hpp
        include/ludi/geom/detail/term.hpp
        include/ludi/geom/detail/vector.hpp
        include/ludi/geom/dihedral.hpp
        include/ludi/geom/embedding.hpp
        include/ludi/geom/format.hpp
        include/ludi/geom/index.hpp
        include/ludi/geom/labelled.hpp
        include/ludi/geom/labels.hpp
        include/ludi/geom/labels/algebraic.hpp
        include/ludi/geom/labels/battleship.hpp
        include/ludi/geom/labels/labels.hpp
        include/ludi/geom/labels/numeric.hpp
        include/ludi/geom/labels/othello.hpp
        include/ludi/geom/labels/shogi.hpp
        include/ludi/geom/origin.hpp
        include/ludi/geom/padded.hpp
        include/ludi/geom/played.hpp
        include/ludi/geom/ray.hpp
        include/ludi/geom/rect.hpp
        include/ludi/geom/region.hpp
        include/ludi/geom/square.hpp
        include/ludi/geom/step.hpp
        include/ludi/geom/symmetries.hpp
        include/ludi/geom/tuple.hpp
        include/ludi/geom/vector.hpp
)

# Bit boards are a second target over xstd-bits, so that ludi::geom keeps no dependency at all.
option(LUDI_GEOM_BIT_BOARD "Build ludi::bit_board, the embedding's bit boards over xstd-bits" ${PROJECT_IS_TOP_LEVEL})
if(LUDI_GEOM_BIT_BOARD)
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
    add_library(ludi::bit_board ALIAS ${PROJECT_NAME}_bit_board)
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
            include/ludi/geom/bit_board.hpp
            include/ludi/geom/detail/bit_board.hpp
    )
endif()

# Tests and examples (and their Boost.Test dependency) only exist when
# ludi-geom itself is being developed. Consumers vendoring this directory via
# add_subdirectory or FetchContent get just the header-only target, with no
# BUILD_TESTING workaround required on their side.
if(PROJECT_IS_TOP_LEVEL)
    include(CTest)
    if(BUILD_TESTING)
        include(cmake/ludi-geomWarnings.cmake)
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
    NAMESPACE ludi::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
)

if(LUDI_GEOM_BIT_BOARD)
    install(
        TARGETS ${PROJECT_NAME}_bit_board
        EXPORT ${PROJECT_NAME}BitBoardTargets
        FILE_SET HEADERS
    )
    install(
        EXPORT ${PROJECT_NAME}BitBoardTargets
        NAMESPACE ludi::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
    )
endif()

# Package config + version files, so consumers can locate the installed
# package with find_package(ludi-geom CONFIG). ARCH_INDEPENDENT because a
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
