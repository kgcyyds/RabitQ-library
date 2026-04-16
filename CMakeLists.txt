cmake_minimum_required (VERSION 3.10)

project(RaBitQLib LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(CheckCXXCompilerFlag)

include_directories(${PROJECT_SOURCE_DIR}/include)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(RABITQ_COMMON_FLAGS "-Wall -Ofast -Wextra -fpic -ftree-vectorize -fexceptions")

if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(arm64|aarch64|ARM64)$")
    set(RABITQ_ARCH_FLAGS "-mcpu=native")
else()
    set(RABITQ_ARCH_FLAGS "-march=native")
endif()

check_cxx_compiler_flag("${RABITQ_ARCH_FLAGS}" RABITQ_HAS_ARCH_FLAGS)
if(RABITQ_HAS_ARCH_FLAGS)
    set(RABITQ_COMMON_FLAGS "${RABITQ_COMMON_FLAGS} ${RABITQ_ARCH_FLAGS}")
endif()

if(NOT APPLE)
    set(RABITQ_COMMON_FLAGS "${RABITQ_COMMON_FLAGS} -lrt")
endif()

find_package(OpenMP QUIET)
if(OpenMP_CXX_FOUND)
    set(RABITQ_COMMON_FLAGS "${RABITQ_COMMON_FLAGS} ${OpenMP_CXX_FLAGS}")
endif()

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${RABITQ_COMMON_FLAGS}")

option(RABITQ_BUILD_SAMPLE "Build sample binaries" ON)
if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(arm64|aarch64|ARM64)$")
    set(RABITQ_BUILD_SAMPLE OFF CACHE BOOL "Build sample binaries" FORCE)
endif()

if(RABITQ_BUILD_SAMPLE)
    add_subdirectory(sample)
endif()

add_library(rabitq_headers INTERFACE)

target_include_directories(rabitq_headers INTERFACE ${PROJECT_SOURCE_DIR}/include)

# Testing
option(RABITQ_BUILD_TESTS "Build tests" OFF)

if(RABITQ_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()