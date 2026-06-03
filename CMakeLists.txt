cmake_minimum_required(VERSION 3.16)

project(DroneSwarmSimulator VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

add_executable(drone_simulator
    visualization/src/main.cpp
    visualization/src/Renderer.cpp
    simulator-core/src/GridMap.cpp
    simulator-core/src/Battery.cpp
    simulator-core/src/Drone.cpp
)

target_include_directories(drone_simulator PRIVATE
    simulator-core/include
    visualization/include
)

target_link_libraries(drone_simulator PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)