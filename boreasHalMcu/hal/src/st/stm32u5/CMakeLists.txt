file(GLOB_RECURSE stm32u5_SRC Drivers/STM32U5xx_HAL_Driver/*.c hal/*.c)

add_library(stm32u5_boreasHal INTERFACE)

target_compile_options(stm32u5_boreasHal INTERFACE -mcpu=cortex-m33 -mthumb -mthumb-interwork -mfloat-abi=hard
        -mfpu=fpv4-sp-d16 -ffunction-sections -fdata-sections -fno-common -fmessage-length=0)
target_link_options(stm32u5_boreasHal INTERFACE -mcpu=cortex-m33 -mthumb -mthumb-interwork -mfloat-abi=hard
        -mfpu=fpv4-sp-d16 -ffunction-sections -fdata-sections -fno-common -fmessage-length=0)
target_compile_definitions(stm32u5_boreasHal INTERFACE STM32U5 MATH_FLAGS ARM_MATH_CM33 ARM_MATH_MATRIX_CHECK ARM_MATH_ROUNDING)
target_link_libraries(stm32u5_boreasHal INTERFACE boreasHalMcu STM32_COMMON)
target_include_directories(stm32u5_boreasHal INTERFACE
        Drivers/CMSIS/Device/ST/STM32U5xx/Include
        Drivers/CMSIS/Include
        Drivers/STM32U5xx_HAL_Driver/Inc/Legacy
        Drivers/STM32U5xx_HAL_Driver/Inc
        hal/peripheral
        hal
)

target_sources(stm32u5_boreasHal INTERFACE ${stm32u5_SRC})

add_library(STM32U575xx_boreasHal INTERFACE)
target_compile_definitions(STM32U575xx_boreasHal INTERFACE STM32U575xx)
target_sources(STM32U575xx_boreasHal INTERFACE Startup/startup_stm32u575xx.s)
target_link_libraries(STM32U575xx_boreasHal INTERFACE stm32u5_boreasHal)

add_library(STM32U585xx_boreasHal INTERFACE)
target_compile_definitions(STM32U585xx_boreasHal INTERFACE STM32U585xx)
target_sources(STM32U585xx_boreasHal INTERFACE Startup/startup_stm32u585xx.s)
target_link_libraries(STM32U585xx_boreasHal INTERFACE stm32u5_boreasHal)

add_subdirectory(Middlewares/ST/STM32_USB_Device_Library)
add_subdirectory(Middlewares/ST/STM32_TouchSensing_Library)