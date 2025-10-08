cmake_minimum_required(VERSION 3.10)
project(rf_tests)

# Set the C standard
set(CMAKE_C_STANDARD 99)

# Include directories
include_directories(
    ../..
    ../../device
    ../../inc
    ../../drivers
    /opt/homebrew/include
)

# Source files
set(SRC_FILES
    ../../rf_refactor.c
    rf_refactor_testing.c
    rf_test_mock.c
)

# Add the executable
add_executable(run_tests ${SRC_FILES})

# Link libraries
target_link_libraries(run_tests
    /opt/homebrew/lib/libcunit.dylib
)
