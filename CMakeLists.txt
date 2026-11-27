cmake_minimum_required(VERSION 3.16)
project(demo CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Release)

find_package(OpenCV REQUIRED)

add_executable(homework1 homework1.cpp)
target_include_directories(homework1 PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(homework1 PRIVATE ${OpenCV_LIBS})

add_executable(color color.cpp)
target_include_directories(color PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(color PRIVATE ${OpenCV_LIBS})

add_executable(homework2_1 homework2_1.cpp)
target_include_directories(homework2_1 PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(homework2_1 PRIVATE ${OpenCV_LIBS})

add_executable(homework2_2 homework2_2.cpp)
target_include_directories(homework2_2 PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(homework2_2 PRIVATE ${OpenCV_LIBS})