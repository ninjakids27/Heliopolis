cmake_minimum_required(VERSION 3.16)
project(MD)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Fetch GoogleTest (fixed full archive URL)
include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.18.0
        GIT_SHALLOW    TRUE
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE) # Prevents Windows linker issues
FetchContent_MakeAvailable(googletest)

# 2. Locate static GMP libraries
get_filename_component(MINGW_BIN_DIR ${CMAKE_CXX_COMPILER} DIRECTORY)
get_filename_component(MINGW_ROOT_DIR ${MINGW_BIN_DIR} DIRECTORY)

set(CMAKE_FIND_LIBRARY_SUFFIXES ".a")

find_path(GMP_INCLUDE_DIR gmpxx.h HINTS "${MINGW_ROOT_DIR}/include")
find_library(GMP_LIB gmp HINTS "${MINGW_ROOT_DIR}/lib")
find_library(GMPXX_LIB gmpxx HINTS "${MINGW_ROOT_DIR}/lib")

if(NOT GMP_INCLUDE_DIR OR NOT GMP_LIB OR NOT GMPXX_LIB)
    message(FATAL_ERROR "GMP (with C++ bindings) not found. On MSYS2, install it with: pacman -S mingw-w64-ucrt-x86_64-gmp, and build this project with the UCRT64 toolchain.")
endif()

# 3. Shared library for your math code + GMP settings
add_library(MD_core STATIC
        src/MDMath/Matrix.h
        src/MDMath/NumberTheoryOPS.cpp
        src/MDMath/NumberTheoryOPS.h
        src/ANSI_COLORS.h
        src/MDMath/MatrixOPS.h
)
target_include_directories(MD_core PUBLIC src ${GMP_INCLUDE_DIR})
target_link_libraries(MD_core PUBLIC ${GMPXX_LIB} ${GMP_LIB})

# 4. Main application executable
add_executable(MD
        main.cpp
)
target_link_libraries(MD PRIVATE MD_core)
target_link_options(MD PRIVATE -static)

# 5. GoogleTest executable (excludes main.cpp)
enable_testing()
add_executable(MD_tests
        Tests/LinearAlgebraTests.cpp
        Tests/idkWhatMyCodeIsDoing.cpp
)
target_link_libraries(MD_tests PRIVATE MD_core GTest::gtest_main)
target_link_options(MD_tests PRIVATE -static)

include(GoogleTest)
gtest_discover_tests(MD_tests)
