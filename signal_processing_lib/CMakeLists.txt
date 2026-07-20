cmake_minimum_required(VERSION 3.10)

project(signal_processing_lib)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include header files
include_directories(include)

# Create an INTERFACE library
add_library(signal_processing_lib INTERFACE)

# Export include directory
target_include_directories(signal_processing_lib
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Example executable for testing
add_executable(filter_example
    examples/filter_example.cpp
)

target_link_libraries(filter_example
    signal_processing_lib
)