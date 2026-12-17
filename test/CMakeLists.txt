#          Copyright Rein Halbersma 2019-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

add_library(tabula_test_options INTERFACE)

set(cxx_compile_definitions
    BOOST_CONFIG_SUPPRESS_OUTDATED_MESSAGE  # https://github.com/boostorg/config/issues/207
    BOOST_ALL_NO_LIB
    BOOST_TEST_MAIN
    $<$<CXX_COMPILER_ID:MSVC>:
        _SCL_SECURE_NO_WARNINGS
    >
)

target_compile_definitions(
    tabula_test_options INTERFACE
    ${cxx_compile_definitions}
)
target_link_libraries(
    tabula_test_options INTERFACE
    tabula_warnings
)

# The game boards the tests run on are fixtures, not part of the installed interface.
target_include_directories(
    tabula_test_options INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Each public header is compiled as its own translation unit (linked against
# the same warning flags as the unit tests), proving it is self-sufficient.
set(public_header_dir ${PROJECT_SOURCE_DIR}/include)
file(
    GLOB_RECURSE public_headers
    CONFIGURE_DEPENDS
    RELATIVE ${public_header_dir}
    ${public_header_dir}/tabula/*.hpp
)
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/header_self_sufficiency)

foreach(h ${public_headers})
    # The bit_board headers belong to their own target, built only with TABULA_BIT_BOARD.
    string(FIND ${h} "bit_board" bit_board_position)
    if(NOT bit_board_position EQUAL -1 AND NOT TARGET ${PROJECT_NAME}::bit_board)
        continue()
    endif()
    string(REPLACE "/" "." header_test_id ${h})
    string(REGEX REPLACE "[.]hpp$" "" header_test_id ${header_test_id})
    set(header_test_source ${CMAKE_CURRENT_BINARY_DIR}/header_self_sufficiency/${header_test_id}.cpp)
    # An IWYU pragma because clang-tidy runs misc-include-cleaner over these
    # generated sources too, and the one include is by construction unused; a
    # trailing return type because modernize-use-trailing-return-type flags
    # "int main()".
    file(
        WRITE ${header_test_source}
        "#include <${h}> // IWYU pragma: keep\nauto main() -> int {}\n"
    )

    add_executable(header.${header_test_id} ${header_test_source})
    target_link_libraries(
        header.${header_test_id} PRIVATE
        ${PROJECT_NAME}::${PROJECT_NAME}
        $<$<NOT:$<EQUAL:${bit_board_position},-1>>:${PROJECT_NAME}::bit_board>
        tabula_test_options
    )
    add_test(NAME header.${header_test_id} COMMAND header.${header_test_id})
endforeach()

if(NOT DEFINED Boost_USE_STATIC_LIBS)
    set(Boost_USE_STATIC_LIBS ON)
endif()

find_package(
    Boost CONFIG REQUIRED COMPONENTS
    unit_test_framework
)

set(current_source_dir ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(
    GLOB_RECURSE targets
    CONFIGURE_DEPENDS
    RELATIVE ${current_source_dir}
    ${current_source_dir}/*.cpp
)

foreach(t ${targets})
    cmake_path(GET t PARENT_PATH target_path)
    cmake_path(GET t STEM target_name_we)
    string(REPLACE "/" "." target_id ${target_path}/${target_name_we})
    string(REGEX REPLACE "^[.]" "" target_id ${target_id})

    string(FIND ${t} "bit_board" bit_board_position)
    if(NOT bit_board_position EQUAL -1 AND NOT TARGET ${PROJECT_NAME}::bit_board)
        continue()
    endif()

    add_executable(${target_id} src/${t})

    target_link_libraries(
        ${target_id} PRIVATE
        ${PROJECT_NAME}::${PROJECT_NAME}
        $<$<NOT:$<EQUAL:${bit_board_position},-1>>:${PROJECT_NAME}::bit_board>
        Boost::unit_test_framework
        tabula_test_options
    )

    add_test(NAME ${target_id} COMMAND ${target_id} --log_level=all)
endforeach()
