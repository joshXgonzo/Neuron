# This is going to be the cmake which compiles all executables for each project

cmake_minimum_required(VERSION 3.23)

project(CppProject)

add_executable(HelloWorld)

target_sources(HelloWorld
  PRIVATE
    01-hello-world.cpp
)