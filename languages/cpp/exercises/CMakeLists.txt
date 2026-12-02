# Builds every C++ exercise. Add one add_executable() line per new exercise.
#   cmake -S . -B build && cmake --build build
#   ./build/<target-name>

cmake_minimum_required(VERSION 3.23)
project(CppExercises CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -Wpedantic)

# add_executable <target_namee> <source path>
add_executable(01-hello-world 01-hello-world/01-hello-world.cpp)
add_executable(02-types-init-auto 02-types-init-auto/brace-init.cpp)