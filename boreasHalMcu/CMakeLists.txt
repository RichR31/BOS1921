set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_VERSION 1)

cmake_minimum_required(VERSION 3.31)

# specify cross compilers and tools
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

if (EXISTS "cmake-project-utils.cmake")
    include(cmake-project-utils.cmake)
endif ()

add_subdirectory(hal)
add_subdirectory(pcb)


