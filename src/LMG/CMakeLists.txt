cmake_minimum_required(VERSION 3.10)

# Add the header files to the include path
include_directories(${CMAKE_SOURCE_DIR}/src/include/LMG)
include_directories(${CMAKE_SOURCE_DIR}/src/include/LMG/LME)
# List all source files
set(SOURCES
    LMG/AES_encryption.cpp,
    LMG/License.cpp,
    LMG/make_encryption.cpp,
    LMG/make_license.cpp
)


# Create the static library
add_library(math STATIC ${SOURCES})

# Define output library file format for different platforms
if(WIN32)
    set_target_properties(math PROPERTIES OUTPUT_NAME "LMG")
else()
    set_target_properties(math PROPERTIES OUTPUT_NAME "LMG")
endif()
