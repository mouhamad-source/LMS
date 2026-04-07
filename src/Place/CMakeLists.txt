cmake_minimum_required(VERSION 3.10)

# Add the header files to the include path
include_directories(${CMAKE_SOURCE_DIR}/src/include/LMI)

# List all source files
set(SOURCES
    LMI/install.cpp,
    LMI/dllmain.cpp,
    LMI/Encryption/Encryption.cpp
)

include_directories(${CMAKE_SOURCE_DIR}/src/include/LMI/Encryption)

# Create the static library
add_library(math STATIC ${SOURCES})

# Define output library file format for different platforms
if(WIN32)
    set_target_properties(math PROPERTIES OUTPUT_NAME "LMI")
else()
    set_target_properties(math PROPERTIES OUTPUT_NAME "LMI")
endif()
