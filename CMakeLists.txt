# ============================================================================
# Build alternativ cu CMake pentru "Motor de Cautare Simplu".
#   mkdir build && cd build && cmake .. && cmake --build .
#   ctest            # ruleaza testele
# ============================================================================
cmake_minimum_required(VERSION 3.10)
project(MotorCautare CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_CXX_FLAGS)
    set(CMAKE_CXX_FLAGS "-Wall -Wextra -Wpedantic")
endif()

include_directories(${CMAKE_SOURCE_DIR}/include)

# Biblioteca cu logica (toate sursele mai putin main.cpp).
file(GLOB LIB_SOURCES "${CMAKE_SOURCE_DIR}/src/*.cpp")
list(REMOVE_ITEM LIB_SOURCES "${CMAKE_SOURCE_DIR}/src/main.cpp")
add_library(motor_lib STATIC ${LIB_SOURCES})

# Aplicatia principala.
add_executable(motor src/main.cpp)
target_link_libraries(motor PRIVATE motor_lib)

# Testele unitare.
enable_testing()
add_executable(teste tests/test_main.cpp)
target_include_directories(teste PRIVATE ${CMAKE_SOURCE_DIR}/tests)
target_link_libraries(teste PRIVATE motor_lib)
add_test(NAME teste_unitare COMMAND teste)
