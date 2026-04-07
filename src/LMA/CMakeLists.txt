cmake_minimum_required(VERSION 3.10)

# Add the header files to the include path
include_directories(${CMAKE_SOURCE_DIR}/src/include/LMA)

# List all source files
set(SOURCES
    LMA/DeviceFactory.cpp,
    LMA/DeviceID.cpp
    LMA/dllmain.cpp
	
)
if(WIN32)
    include_directories(${CMAKE_SOURCE_DIR}/src/include/LMA/platform/win/DeviceWin.h)
    set(SOURCES 
        LMA/platform/win/DeviceWin.cpp
else()
    include_directories(${CMAKE_SOURCE_DIR}/src/include/LMA/platform/linux/DeviceLinux.h)
    set(SOURCES 
        LMA/platform/Linux/DeviceLinux.cpp
endif()
# Create the static library
add_library(math STATIC ${SOURCES})

# Define output library file format for different platforms
if(WIN32)
    set_target_properties(math PROPERTIES OUTPUT_NAME "LMA")
else()
    set_target_properties(math PROPERTIES OUTPUT_NAME "LMA")
endif()
