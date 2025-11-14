
file(GLOB_RECURSE stm32g0_SRC Drivers/*.* hal/*.c)

add_library(stm32g0_boreasHal INTERFACE)
target_compile_definitions(stm32g0_boreasHal INTERFACE STM32G0)
target_compile_options(stm32g0_boreasHal INTERFACE -mfloat-abi=soft -mcpu=cortex-m0 -mthumb -mthumb-interwork
        -ffunction-sections -fdata-sections -fno-common -fmessage-length=0)
target_link_options(stm32g0_boreasHal INTERFACE -mfloat-abi=soft -mcpu=cortex-m0 -mthumb -mthumb-interwork
        -ffunction-sections -fdata-sections -fno-common -fmessage-length=0)
target_link_libraries(stm32g0_boreasHal INTERFACE boreasHalMcu STM32_COMMON)
target_include_directories(stm32g0_boreasHal INTERFACE
        Drivers/CMSIS/Device/ST/STM32G0xx/Include
        Drivers/CMSIS/Include
        Drivers/STM32G0xx_HAL_Driver/Inc/Legacy
        Drivers/STM32G0xx_HAL_Driver/Inc
        hal/peripheral
        hal)

target_sources(stm32g0_boreasHal INTERFACE ${stm32g0_SRC})

add_library(STM32G051XX_boreasHal INTERFACE)
target_compile_definitions(STM32G051XX_boreasHal INTERFACE STM32G051xx)
target_sources(STM32G051XX_boreasHal INTERFACE Startup/startup_stm32g051xx.s)
target_link_libraries(STM32G051XX_boreasHal INTERFACE stm32g0_boreasHal)

add_library(STM32G071XX_boreasHal INTERFACE)
target_compile_definitions(STM32G071XX_boreasHal INTERFACE STM32G071xx )
target_sources(STM32G071XX_boreasHal INTERFACE Startup/startup_stm32g071xx.s)
target_link_libraries(STM32G071XX_boreasHal INTERFACE stm32g0_boreasHal)
