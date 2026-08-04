cmake_minimum_required(VERSION 3.15)
project(itch_feed_handler)
set(CMAKE_CXX_STANDARD 17)

add_executable(feed_handler
    ${CMAKE_SOURCE_DIR}/src/main.cpp
    ${CMAKE_SOURCE_DIR}/src/itch_parser.cpp
)
target_include_directories(feed_handler PRIVATE ${CMAKE_SOURCE_DIR}/include)