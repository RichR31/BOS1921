add_library(STM32_COMMON INTERFACE)

if ("${CMAKE_BUILD_TYPE}" STREQUAL "Debug")
    target_compile_definitions(STM32_COMMON INTERFACE USE_FULL_ASSERT)
endif ()

add_subdirectory(stm32/common)
add_subdirectory(stm32/usb)

add_subdirectory(stm32f0)
add_subdirectory(stm32f4)
add_subdirectory(stm32g0)
add_subdirectory(stm32h5)
add_subdirectory(stm32h7)
add_subdirectory(stm32u5)



