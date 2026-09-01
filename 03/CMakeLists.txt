cmake_minimum_required(VERSION 3.20)
project(exemplo_poco CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Poco REQUIRED Foundation Net)

add_executable(app_example main.cpp)

target_link_libraries(
    app_example
    PRIVATE
    Poco::Foundation Poco::Net
)
