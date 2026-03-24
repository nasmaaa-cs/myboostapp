cmake_minimum_required(VERSION 3.21)
project(task2)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE uring)
