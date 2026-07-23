cmake_minimum_required(VERSION 3.8)
project(signal_processor_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(signal_interfaces REQUIRED)

include_directories(
  include
  ${PROJECT_SOURCE_DIR}/../../../signal_processing_lib/include
)

add_executable(signal_processor_node
  src/signal_processor_node.cpp
  ${PROJECT_SOURCE_DIR}/../../../signal_processing_lib/src/moving_average.cpp
  ${PROJECT_SOURCE_DIR}/../../../signal_processing_lib/src/low_pass.cpp
  ${PROJECT_SOURCE_DIR}/../../../signal_processing_lib/src/median_filter.cpp
)

ament_target_dependencies(signal_processor_node
  rclcpp
  std_msgs
  signal_interfaces
)

install(TARGETS
  signal_processor_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()