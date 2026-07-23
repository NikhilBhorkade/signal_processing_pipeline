cmake_minimum_required(VERSION 3.10)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(signal_processing_lib)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(pybind11 REQUIRED)

add_library(signal_processing_lib INTERFACE)

target_include_directories(signal_processing_lib
    INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Example executable
add_executable(filter_example
    examples/filter_example.cpp
)

target_link_libraries(filter_example
    signal_processing_lib
)

# Python module
pybind11_add_module(signal_processing_cpp
    bindings/pybind_module.cpp
)

target_link_libraries(signal_processing_cpp
    PRIVATE signal_processing_lib
)

add_executable(dataset_filter
    examples/dataset_filter.cpp
)

target_include_directories(dataset_filter PRIVATE include)