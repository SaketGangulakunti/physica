cmake_minimum_required(VERSION 3.16)
project(PHYSICA VERSION 0.1.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(PHYSICA_BUILD_TESTS "Build unit tests" ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_TTF REQUIRED SDL2_ttf)

include_directories(${CMAKE_SOURCE_DIR}/include ${SDL2_INCLUDE_DIRS} ${SDL2_TTF_INCLUDE_DIRS})
link_directories(${SDL2_LIBRARY_DIRS} ${SDL2_TTF_LIBRARY_DIRS})

set(PHYSICA_SOURCES src/main.cpp src/world.cpp)

add_executable(PHYSICA ${PHYSICA_SOURCES})
target_link_libraries(PHYSICA PRIVATE ${SDL2_LIBRARIES} ${SDL2_TTF_LIBRARIES} m)
target_compile_options(PHYSICA PRIVATE ${SDL2_CFLAGS_OTHER} -Wall -Wextra)

if(PHYSICA_BUILD_TESTS)
    enable_testing()
    add_executable(physica_tests tests/test_basic.cpp src/world.cpp)
    target_include_directories(physica_tests PRIVATE ${CMAKE_SOURCE_DIR}/include)
    target_link_libraries(physica_tests PRIVATE m)
    add_test(NAME BasicPhysics COMMAND physica_tests)
endif()

message(STATUS "PHYSICA ${PROJECT_VERSION} configured (scientific grade 2D)")
