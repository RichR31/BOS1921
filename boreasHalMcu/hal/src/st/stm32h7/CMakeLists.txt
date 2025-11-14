
file(GLOB_RECURSE stm32h7_SRC Drivers/STM32H7xx_HAL_Driver/*.c hal/*.c)

add_library(stm32h7_boreasHal INTERFACE)
target_compile_definitions(stm32h7_boreasHal INTERFACE STM32H7)
target_compile_options(stm32h7_boreasHal INTERFACE -mcpu=cortex-m7 -mthumb -mthumb-interwork -mfloat-abi=hard
        -mfpu=fpv4-sp-d16 -ffunction-sections -fdata-sections -fno-common -fmessage-length=0)
target_link_options(stm32h7_boreasHal INTERFACE -mcpu=cortex-m7 -mthumb -mthumb-interwork -mfloat-abi=hard
        -mfpu=fpv4-sp-d16 -ffunction-sections -fdata-sections -fno-common -fmessage-length=0)
target_link_libraries(stm32h7_boreasHal INTERFACE boreasHalMcu STM32_COMMON)
target_include_directories(stm32h7_boreasHal INTERFACE
        Drivers/CMSIS/Device/ST/STM32H7xx/Include
        Drivers/CMSIS/Include
        Drivers/STM32H7xx_HAL_Driver/Inc/Legacy
        Drivers/STM32H7xx_HAL_Driver/Inc
        hal/peripheral
        hal)
target_sources(stm32h7_boreasHal INTERFACE ${stm32h7_SRC})

add_library(STM32H7A3XXQ_boreasHal INTERFACE)
target_compile_definitions(STM32H7A3XXQ_boreasHal INTERFACE STM32H7A3xxQ)
target_sources(STM32H7A3XXQ_boreasHal INTERFACE Startup/startup_stm32h7a3xxq.s)
target_link_libraries(STM32H7A3XXQ_boreasHal INTERFACE stm32h7_boreasHal)

add_subdirectory(Middlewares/ST/STM32_USB_Device_Library)