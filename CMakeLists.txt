cmake_minimum_required(VERSION 3.15)
project(SysmanWeb VERSION 0.1.0 LANGUAGES CXX)
enable_testing()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)
set(LIB_DIR ${CMAKE_SOURCE_DIR}/src/lib)
set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/include)
set(TEST_SRC_DIR ${CMAKE_SOURCE_DIR}/test)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message(STATUS "Debug mode enabled")
    add_compile_definitions(DEBUG)
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    message(STATUS "Release mode enabled")
    add_compile_definitions(RELEASE)
endif()

file(GLOB SOURCES ${SRC_DIR}/*.cpp)
file(GLOB INCLUDES ${INCLUDE_DIR}/*.hpp)
file(GLOB TEST_SRC ${TEST_SRC_DIR}/*.cpp)

add_library(time SHARED ${LIB_DIR}/time.cpp)
add_library(issue SHARED ${LIB_DIR}/issue.cpp)
add_library(diskfree SHARED ${LIB_DIR}/diskfree.cpp)
add_library(process SHARED ${LIB_DIR}/process.cpp)
add_executable(main ${SOURCES})
# add test
add_executable(mytest ${TEST_SRC})
add_test(NAME run_test COMMAND mytest)
# add run command
add_custom_target(run COMMAND main DEPENDS main WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

target_include_directories(main PRIVATE ${INCLUDE_DIR})
target_include_directories(time PRIVATE ${INCLUDE_DIR})
target_include_directories(issue PRIVATE ${INCLUDE_DIR})
target_include_directories(diskfree PRIVATE ${INCLUDE_DIR})
target_include_directories(process PRIVATE ${INCLUDE_DIR})
target_include_directories(mytest PRIVATE ${INCLUDE_DIR})
target_link_libraries(main PRIVATE time issue diskfree process)

target_compile_options(main PRIVATE
    $<$<CONFIG:Debug>:-g>
    $<$<CONFIG:Release>:-O3>
)

include(GNUInstallDirs)
install(TARGETS main RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
