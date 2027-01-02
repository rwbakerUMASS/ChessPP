cmake_minimum_required(VERSION 3.16)

project(ChessPP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

function(chesspp_configure_target target)
    target_include_directories(${target} PRIVATE
        include
        include/agents
        include/evaluators
    )

    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra)
    endif()
endfunction()

add_executable(ChessPP
    src/agents/minimax.cpp
    src/attack_tables.cpp
    src/bitboard.cpp
    src/evaluators/psq_table_eval.cpp
    src/evaluators/raw_material_eval.cpp
    src/logger.cpp
    src/main.cpp
    src/move_generator.cpp
    src/state.cpp
)
chesspp_configure_target(ChessPP)

include(CTest)

add_executable(state_test
    test/state_test.cpp
    src/attack_tables.cpp
    src/bitboard.cpp
    src/logger.cpp
    src/move_generator.cpp
    src/state.cpp
)
chesspp_configure_target(state_test)
add_test(NAME state_test COMMAND state_test)

add_executable(bitboard_test
    test/bitboard_test.cpp
    src/bitboard.cpp
    src/logger.cpp
)
chesspp_configure_target(bitboard_test)
add_test(NAME bitboard_test COMMAND bitboard_test)

add_executable(move_generator_benchmark
    test/move_generator_benchmark.cpp
    src/attack_tables.cpp
    src/bitboard.cpp
    src/logger.cpp
    src/move_generator.cpp
    src/state.cpp
)
chesspp_configure_target(move_generator_benchmark)
add_test(NAME move_generator_benchmark COMMAND move_generator_benchmark)

option(ENABLE_COVERAGE "Enable code coverage" OFF)
if(ENABLE_COVERAGE)
    target_compile_options(state_test PRIVATE -O0 -g --coverage)
    target_link_options(state_test PRIVATE --coverage)
    target_compile_options(bitboard_test PRIVATE -O0 -g --coverage)
    target_link_options(bitboard_test PRIVATE --coverage)
endif()