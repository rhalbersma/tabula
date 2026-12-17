#          Copyright Rein Halbersma 2019-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

cmake_minimum_required(VERSION 3.28)
project(consumer_find_package LANGUAGES CXX)

# CMAKE_PREFIX_PATH names the install tree the caller just populated.
find_package(tabula 0.4.0 CONFIG REQUIRED)

add_executable(main ../main.cpp)
target_link_libraries(main PRIVATE tabula::tabula)

# An install that carries bit boards brings xstd-bits back in through find_dependency.
if(TARGET tabula::bit_board)
    add_executable(bit_board ../bit_board.cpp)
    target_link_libraries(bit_board PRIVATE tabula::bit_board)
endif()
