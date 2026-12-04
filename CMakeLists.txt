cmake_minimum_required(VERSION 3.14)
project(MyProject CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(core
    src/Triangle.cpp
    src/Circle.cpp
    src/Rectangle.cpp
    src/Stream_factory.cpp
    src/Random_factory.cpp
    src/Figure_registry.cpp
)
target_include_directories(core PUBLIC headers)

add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE core)

enable_testing()
add_subdirectory(test)