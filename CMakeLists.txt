cmake_minimum_required(VERSION 3.20)

project(KungFuChess VERSION 1.0 LANGUAGES CXX)

# ==========================
# C++ Standard
# ==========================

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ==========================
# Include directories
# ==========================

include_directories(${PROJECT_SOURCE_DIR}/src)
include_directories(${PROJECT_SOURCE_DIR}/include)

# ==========================
# Collect all source files
# ==========================

file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
)

# ==========================
# Core library
# ==========================

add_library(kungfu_chess_core STATIC
    ${GAME_SOURCES}
)

target_include_directories(kungfu_chess_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/src
)

# ==========================
# Main executable (optional)
# ==========================

if(EXISTS "${PROJECT_SOURCE_DIR}/src/main.cpp")

    add_executable(kungfu_chess_app
        src/main.cpp
    )

    target_link_libraries(kungfu_chess_app
        PRIVATE
            kungfu_chess_core
    )

endif()

# ==========================
# Testing
# ==========================

enable_testing()

file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/tests/*.cpp"
)

if(TEST_SOURCES)

    add_executable(kungfu_chess_tests
        ${TEST_SOURCES}
    )

    target_link_libraries(kungfu_chess_tests
        PRIVATE
            kungfu_chess_core
    )

    add_test(
        NAME KungFuChessTests
        COMMAND kungfu_chess_tests
    )

endif()