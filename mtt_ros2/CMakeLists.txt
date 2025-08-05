cmake_minimum_required(VERSION 3.5)
project(mtt_ros2)

# Default to C++17
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(MTTracking REQUIRED)
find_package(mtt_ros2_msgs REQUIRED)

add_executable(mtt_ros2_node src/mtt_ros2_node.cpp)
ament_target_dependencies(mtt_ros2_node rclcpp sensor_msgs cv_bridge mtt_ros2_msgs)
target_link_libraries(mtt_ros2_node
  mtracking
  mdetection
)

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
endif()

install(TARGETS
  mtt_ros2_node
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
