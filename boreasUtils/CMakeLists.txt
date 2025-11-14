cmake_minimum_required(VERSION 3.21)

# specify cross compilers and tools
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

project(boreasUtils LANGUAGES C CXX)

# project settings
set(CMAKE_C_STANDARD 99)

if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cmake-project-utils.cmake")
    include(cmake-project-utils.cmake)
endif ()

add_library(${PROJECT_NAME} INTERFACE)
target_sources(${PROJECT_NAME} INTERFACE
        src/data.c
        src/dataReader.c
        src/dataWriter.c
        src/fastCrc.c
        src/mathUtils.c
        src/circularBuffer/circularBuffer.c
)
target_include_directories(${PROJECT_NAME} INTERFACE include)

if (UNIT_TEST)

    add_library(${PROJECT_NAME}_fastCrc STATIC "src/fastCrc.c")
    target_include_directories(${PROJECT_NAME}_fastCrc PUBLIC "include")

    add_library(${PROJECT_NAME}_data STATIC "src/data.c")
    target_include_directories(${PROJECT_NAME}_data PUBLIC "include")

    add_library(${PROJECT_NAME}_dataWriter STATIC "src/dataWriter.c")
    target_include_directories(${PROJECT_NAME}_dataWriter PUBLIC "include")

    add_library(${PROJECT_NAME}_dataReader STATIC "src/dataReader.c")
    target_include_directories(${PROJECT_NAME}_dataReader PUBLIC "include")

    add_library(${PROJECT_NAME}_circularBuffer STATIC "src/circularBuffer/circularBuffer.c")
    target_include_directories(${PROJECT_NAME}_circularBuffer PUBLIC "include")

    #if directory exists, add tests
    if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests")
        add_subdirectory(tests)
    endif ()

endif ()