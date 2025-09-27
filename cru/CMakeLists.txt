cmake_minimum_required(VERSION 3.26)
project(crucialEvents)

set(CMAKE_CXX_STANDARD 17)

add_executable(crucialEvents main.cpp
        src/eventData.cpp
        src/eventData.h
        src/metricTree.h
        src/metricTree.cpp)
