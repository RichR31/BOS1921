
file(GLOB_RECURSE stm32h5_SRC Drivers/*.* hal/*.c)

add_library(stm32h5_boreasHal INTERFACE)
target_compile_definitions(stm32h5_boreasHal INTERFACE STM32H5 MATH_FLAGS ARM_MATH_CM33 ARM_MATH_MATRIX_CHECK
        ARM_MATH_ROUNDING)
target_compile_options(stm32h5_boreasHal INTERFACE -mcpu=cortex-m33 -mthumb -mthumb-interwork -mfloat-abi=hard
        -mfpu=fpv4-sp-d16 -ffunction-sections -fdata-sections -fno-common -fmessage-length=0)
target_link_options(stm32h5_boreasHal INTERFACE -mcpu=cortex-m33 -mthumb -mthumb-interwork -mfloat-abi=hard
        -mfpu=fpv4-sp-d16 -ffunction-sections -fdata-sections -fno-common -fmessage-length=0)
target_link_libraries(stm32h5_boreasHal INTERFACE boreasHalMcu STM32_COMMON)
target_include_directories(stm32h5_boreasHal INTERFACE
        Drivers/CMSIS/Device/ST/STM32H5xx/Include
        Drivers/CMSIS/Include
        Drivers/STM32H5xx_HAL_Driver/Inc/Legacy
        Drivers/STM32H5xx_HAL_Driver/Inc
        hal/peripheral
        hal)

target_sources(stm32h5_boreasHal INTERFACE ${stm32h5_SRC})

add_library(STM32H563XX_boreasHal INTERFACE)
target_compile_definitions(STM32H563XX_boreasHal INTERFACE STM32H563xx)
target_sources(STM32H563XX_boreasHal INTERFACE Startup/startup_stm32h563xx.s)
target_link_libraries(STM32H563XX_boreasHal INTERFACE stm32h5_boreasHal)

add_subdirectory(Middlewares/ST/STM32_USB_Device_Library)
