cmake_minimum_required(VERSION 3.25)
project(MyFirstGame)

set(CMAKE_CXX_STANDARD 17)

find_package(raylib REQUIRED)

add_executable(my_first_game main.cpp)
target_link_libraries(my_first_game PRIVATE raylib)
