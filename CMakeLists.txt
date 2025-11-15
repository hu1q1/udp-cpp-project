cmake_minimum_required(VERSION 3.10)
project(MyProject)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(third-party/include)
add_compile_definitions(ASIO_HEADER_ONLY)

add_executable(server src/server.cpp)
add_executable(client src/client.cpp)
