cmake_minimum_required(VERSION 3.10)
project(prog)

set(CMAKE_CXX_STANDARD 20)

set(SOURCES 
    main.cpp
    DirectedGraph.cpp
)
    
set(HEADERS
    DirectedGraph.hpp
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})