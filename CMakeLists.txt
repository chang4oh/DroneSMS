# 1. Set the minimum version of CMake required to build the project
cmake_minimum_required(VERSION 3.15...3.25)

# 2. Name your project and specify the programming language (CXX = C++)
project(MyProject VERSION 1.0 LANGUAGES CXX)

# 3. Create an executable target named "my_program" from "main.cpp"
add_executable(
    my_program
    main.cpp
    DroneSMS.cpp
    ReentryCollision.cpp
)

target_compile_features(my_program PRIVATE cxx_std_11)
