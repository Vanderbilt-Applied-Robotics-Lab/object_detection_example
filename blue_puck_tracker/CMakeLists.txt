cmake_minimum_required(VERSION 3.8)
project(blue_puck_tracker)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(OpenCV REQUIRED COMPONENTS
    core
    imgproc
    calib3d
)
find_package(Eigen3 REQUIRED)

## INCLUDE(S)
include_directories(include)

# executables
add_executable(blue_puck_tracker src/blue_puck_tracker.cpp)

# dependencies
ament_target_dependencies(blue_puck_tracker
  rclcpp
  sensor_msgs
  cv_bridge
)

target_link_libraries(blue_puck_tracker
    ${OpenCV_LIBS}
)


install(TARGETS blue_puck_tracker
  DESTINATION lib/${PROJECT_NAME})


ament_package()
