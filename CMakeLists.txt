cmake_minimum_required(VERSION 3.23)

project(Sorting VERSION 1.0)

set(SRCS
    src/main.cpp)

add_executable(Sorting ${SRCS})

target_include_directories(Sorting
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src)

#SFML
find_package(SFML 2 REQUIRED COMPONENTS graphics audio network)

target_link_libraries(Sorting PRIVATE sfml-graphics sfml-audio sfml-network)