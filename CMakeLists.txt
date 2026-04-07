
cmake_minimum_required(VERSION 3.10)
project(LMA)

set(CMAKE_CXX_STANDARD 17)

# Include directories
include_directories(src/include)


add_subdirectory(src/LMA)
add_subdirectory(src/LMI)
add_subdirectory(src/LMV)
add_subdirectory(src/LMG)
add_subdirectory(src/Place)
add_subdirectory(src/validate)
