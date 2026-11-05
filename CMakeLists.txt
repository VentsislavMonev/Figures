cmake_minimum_required(VERSION 3.14)
project(MyProject CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Everything except main.cpp goes into a library so tests can link to it
add_library(core
    src/calculator.cpp
    src/Triangle.cpp
)
target_include_directories(core PUBLIC headers)

add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE core)

enable_testing()
add_subdirectory(test)