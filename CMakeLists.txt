cmake_minimum_required(VERSION 3.28)

project(
    avernal-core
    VERSION 0.1.0
    DESCRIPTION "Core library for the Avernal game engine"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

add_library(avernal-core)
add_library(avernal::core ALIAS avernal-core)

target_sources(
    avernal-core
    PRIVATE src/assert.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            include/avernal/core/assert.hpp
            include/avernal/core/id.hpp
)

target_compile_features(avernal-core PUBLIC cxx_std_23)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(avernal-core PRIVATE -Wall -Wextra -Wpedantic)
elseif(MSVC)
    target_compile_options(avernal-core PRIVATE /W4)
endif()

option(AVERNAL_CORE_BUILD_DEMO "Build the Avernal Core demo executable" ON)

if(AVERNAL_CORE_BUILD_DEMO)
    add_executable(avernal-core-demo apps/demo/main.cpp)
    target_link_libraries(avernal-core-demo PRIVATE avernal::core)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options(avernal-core-demo PRIVATE -Wall -Wextra -Wpedantic)
    elseif(MSVC)
        target_compile_options(avernal-core-demo PRIVATE /W4)
    endif()
endif()
