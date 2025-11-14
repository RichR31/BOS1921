# Set CMake project configurations
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_VERSION 1)
cmake_minimum_required(VERSION 3.21)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
project(BOS1921-SDK C ASM)
set(CMAKE_C_STANDARD 11)

option(COMPILE_FOR_DEVKIT "Compile for the BOS1921-Dev-Kit" ON)

add_compile_options(-Wall -Werror -Wno-zero-length-bounds)

if (COMPILE_FOR_DEVKIT)
    add_link_options(${CPU_FLAGS} -specs=nosys.specs)
    if (MCU_ARCH STREQUAL "cortex-m33")
        add_link_options(-T${CMAKE_SOURCE_DIR}/src/stm32/STM32U585xx_FLASH.ld)
    elseif (MCU_ARCH STREQUAL "cortex-m4")
        add_link_options(-T${CMAKE_SOURCE_DIR}/src/stm32/STM32F413ZHTX_FLASH.ld)
    elseif (MCU_ARCH STREQUAL "cortex-m0")
        add_link_options(-T${CMAKE_SOURCE_DIR}/src/stm32/STM32G071RBTx_FLASH.ld)
    else ()
        message(FATAL_ERROR "Unsupported MCU_ARCH: ${MCU_ARCH}")
    endif ()
endif ()

# Adds utility functions to easily generate bin and hex files from elf file
include(elf_conversion.cmake)

########################################################################################################################
# Add cmake-project-utils.cmake if it provided in the project root directory. This file should not be included in the
# release package.
if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cmake-project-utils.cmake")
    include(cmake-project-utils.cmake)
    if (NOT EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/src/appExample/applicationCommon/version.c)
        configure_file("src/appExample/applicationCommon/version.c.in" ${CMAKE_CURRENT_SOURCE_DIR}/src/appExample/applicationCommon/version.c)
    endif ()
endif ()

# Default C Flags
set(CMAKE_C_FLAGS_INIT "-Wall -Werror")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS_INIT}" CACHE STRING "" FORCE)

########################################################################################################################
# Application examples code (based on dk-core)
add_subdirectory(boreasUtils)
add_subdirectory(boreasHalMcu)

add_library(bos-core-lib INTERFACE)
target_include_directories(bos-core-lib INTERFACE  ${CMAKE_SOURCE_DIR}/lib/include)
target_link_libraries(bos-core-lib INTERFACE
        $<$<STREQUAL:${MCU_ARCH},cortex-m0>:${CMAKE_CURRENT_SOURCE_DIR}/lib/libbos1921-cortex-m0-s.a>
        $<$<STREQUAL:${MCU_ARCH},cortex-m4>:${CMAKE_CURRENT_SOURCE_DIR}/lib/libbos1921-cortex-m4-h.a>
        $<$<STREQUAL:${MCU_ARCH},cortex-m33>:${CMAKE_CURRENT_SOURCE_DIR}/lib/libbos1921-cortex-m33-h.a>
        $<$<STREQUAL:${MCU_ARCH},cortex-m55>:${CMAKE_CURRENT_SOURCE_DIR}/lib/libbos1921-cortex-m55-h.a>
)

add_subdirectory(src/appExample)
add_subdirectory(src/simplifiedExample)

########################################################################################################################
# Create a custom target to build all the targets at once
add_custom_target(_BUILD_APPS DEPENDS ${ALL_APPS})
