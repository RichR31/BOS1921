
if(WIN32)
    set(TOOLCHAIN_DIRECTORY "${CMAKE_CURRENT_LIST_DIR}/tool/Toolchain/arm-gnu-toolchain-14.2.rel1-mingw-w64-i686-arm-none-eabi")
    set(COMPILER_EXTENSION ".exe")
else()
    set(TOOLCHAIN_DIRECTORY "${CMAKE_CURRENT_LIST_DIR}/tool/Toolchain/arm-gnu-toolchain-14.2.rel1-x86_64-arm-none-eabi")
    set(COMPILER_EXTENSION "")
endif()

#check if directory exists and is not empty
if(NOT EXISTS "${TOOLCHAIN_DIRECTORY}/bin")
    message(FATAL_ERROR "ARM toolchain not found. Use the script setup_environment.sh to install the toolchain.")
endif ()

set(TOOLCHAIN_PREFIX "${TOOLCHAIN_DIRECTORY}/bin/arm-none-eabi-")
set(CMAKE_C_COMPILER "${TOOLCHAIN_PREFIX}gcc${COMPILER_EXTENSION}")
set(CMAKE_ASM_COMPILER "${TOOLCHAIN_PREFIX}gcc${COMPILER_EXTENSION}")
set(CMAKE_CXX_COMPILER "${TOOLCHAIN_PREFIX}g++${COMPILER_EXTENSION}")
set(CMAKE_OBJCOPY "${TOOLCHAIN_PREFIX}objcopy${COMPILER_EXTENSION}")

set(CMAKE_C_FLAGS_RELEASE_INIT "-Os -Wall -DNDEBUG")
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE_INIT}" CACHE STRING "" FORCE)