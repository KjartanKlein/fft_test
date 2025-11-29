cmake_minimum_required(VERSION 3.21)
project(fft_test
VERSION 0.0.1)

if (NOT DEFINED CMAKE_CXX_STANDARD)
    set(CMAKE_CXX_STANDARD 23)
endif()

set(CMAKE_CXX_COMPILER clang++)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(MAIN_FILE ${CMAKE_SOURCE_DIR}/app/main.cpp)

find_package(benchmark CONFIG REQUIRED)

file(GLOB_RECURSE SRC_FILES
     CONFIGURE_DEPENDS
     ${CMAKE_SOURCE_DIR}/src/*.cpp)

file(GLOB_RECURSE HEADER_FILES
     CONFIGURE_DEPENDS
     ${CMAKE_SOURCE_DIR}/include/*.h
     ${CMAKE_SOURCE_DIR}/include/*.hpp)

add_executable(${PROJECT_NAME}
    ${MAIN_FILE}    
    ${SRC_FILES}
    ${HEADER_FILES}
)

add_executable(benchmark_fft
app/benchmark.cpp
${SRC-FILES}
${HEADER_FILES}
)

target_include_directories(benchmark_fft
    PUBLIC 
    ${CMAKE_SOURCE_DIR}/include
)

target_include_directories(${PROJECT_NAME}
    PUBLIC 
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(benchmark_fft PRIVATE benchmark::benchmark benchmark::benchmark_main)