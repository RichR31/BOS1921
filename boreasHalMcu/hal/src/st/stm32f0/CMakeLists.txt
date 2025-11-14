
file(GLOB_RECURSE stm32f0_SRC Drivers/*.* hal/*.c)

add_library(stm32f0_boreasHal INTERFACE)
target_compile_definitions(stm32f0_boreasHal INTERFACE STM32F0)
target_compile_options(stm32f0_boreasHal INTERFACE -mfloat-abi=soft -mcpu=cortex-m0 -mthumb -mthumb-interwork
        -ffunction-sections -fdata-sections -fno-common -fmessage-length=0)
target_link_options(stm32f0_boreasHal INTERFACE -mfloat-abi=soft -mcpu=cortex-m0 -mthumb -mthumb-interwork
        -ffunction-sections -fdata-sections -fno-common -fmessage-length=0)
target_link_libraries(stm32f0_boreasHal INTERFACE boreasHalMcu STM32_COMMON)
target_include_directories(stm32f0_boreasHal INTERFACE
        Drivers/CMSIS/Device/ST/STM32F0xx/Include
        Drivers/CMSIS/Include
        Drivers/STM32F0xx_HAL_Driver/Inc/Legacy
        Drivers/STM32F0xx_HAL_Driver/Inc
        hal/peripheral
        hal
)

target_sources(stm32f0_boreasHal INTERFACE ${stm32f0_SRC})
target_compile_definitions(stm32f0_boreasHal INTERFACE )


add_library(STM32F071CBTX_boreasHal INTERFACE)
target_compile_definitions(STM32F071CBTX_boreasHal INTERFACE STM32F071xB)
target_sources(STM32F071CBTX_boreasHal INTERFACE Startup/startup_stm32f071cbtx.s)
target_link_libraries(STM32F071CBTX_boreasHal INTERFACE stm32f0_boreasHal)

add_library(STM32F072C8UX_boreasHal INTERFACE)
target_compile_definitions(STM32F072C8UX_boreasHal INTERFACE STM32F072xB)
target_sources(STM32F072C8UX_boreasHal INTERFACE Startup/startup_stm32f072c8ux.s)
target_link_libraries(STM32F072C8UX_boreasHal INTERFACE stm32f0_boreasHal)

add_library(STM32F072CBUX_boreasHal INTERFACE)
target_compile_definitions(STM32F072CBUX_boreasHal INTERFACE STM32F072xB)
target_sources(STM32F072CBUX_boreasHal INTERFACE Startup/startup_stm32f072cbux.s)
target_link_libraries(STM32F072CBUX_boreasHal INTERFACE stm32f0_boreasHal)