cmake_minimum_required(VERSION 3.15)
project(SysmanWeb VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)
set(LIB_DIR ${CMAKE_SOURCE_DIR}/src/lib)
set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/include)

file(GLOB SOURCES ${SRC_DIR}/*.cpp)
file(GLOB INCLUDES ${INCLUDE_DIR}/*.hpp)

add_library(time SHARED ${LIB_DIR}/time.cpp)
add_library(issue SHARED ${LIB_DIR}/issue.cpp)
add_library(diskfree SHARED ${LIB_DIR}/diskfree.cpp)
add_library(process SHARED ${LIB_DIR}/process.cpp)

add_executable(main ${SOURCES})

target_include_directories(main PUBLIC ${INCLUDE_DIR})
target_link_libraries(main PRIVATE time issue diskfree process)

include(GNUInstallDirs)
install(TARGETS main RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
