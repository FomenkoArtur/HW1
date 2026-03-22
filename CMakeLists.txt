cmake_minimum_required(VERSION 3.20)
project(MatrixSum)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED COMPONENTS thread)

add_executable(MatrixSum
    main.cpp
    matrix.cpp
    matrix_sum.cpp
    matrix_add.cpp
    async_sum.cpp
)

target_link_libraries(MatrixSum
    Boost::thread
)

if(UNIX)
    target_link_libraries(MatrixSum pthread)
endif()
