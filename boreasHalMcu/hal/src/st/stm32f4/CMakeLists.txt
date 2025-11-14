
file(GLOB_RECURSE stm32f4_SRC Drivers/*.c hal/*.c)

add_library(stm32f4_boreasHal INTERFACE)
target_compile_definitions(stm32f4_boreasHal INTERFACE STM32F4 MATH_FLAGS ARM_MATH_CM4 ARM_MATH_MATRIX_CHECK ARM_MATH_ROUNDING)
target_compile_options(stm32f4_boreasHal INTERFACE -mcpu=cortex-m4 -mthumb -mthumb-interwork -mfloat-abi=hard
        -mfpu=fpv4-sp-d16 -ffunction-sections -fdata-sections -fno-common -fmessage-length=0)
target_link_options(stm32f4_boreasHal INTERFACE -mcpu=cortex-m4 -mthumb -mthumb-interwork -mfloat-abi=hard
        -mfpu=fpv4-sp-d16 -ffunction-sections -fdata-sections -fno-common -fmessage-length=0)
target_link_libraries(stm32f4_boreasHal INTERFACE boreasHalMcu STM32_COMMON)
target_include_directories(stm32f4_boreasHal INTERFACE
        Drivers/CMSIS/Device/ST/STM32F4xx/Include
        Drivers/CMSIS/Include
        Drivers/STM32F4xx_HAL_Driver/Inc/Legacy
        Drivers/STM32F4xx_HAL_Driver/Inc
        hal/peripheral
        hal
)
target_sources(stm32f4_boreasHal INTERFACE ${stm32f4_SRC})

add_library(STM32F413CHUX_boreasHal INTERFACE)
target_compile_definitions(STM32F413CHUX_boreasHal INTERFACE STM32F413xx)
target_sources(STM32F413CHUX_boreasHal INTERFACE Startup/startup_stm32f413chux.s)
target_link_libraries(STM32F413CHUX_boreasHal INTERFACE stm32f4_boreasHal)

add_library(STM32F413VGHX_boreasHal INTERFACE)
target_compile_definitions(STM32F413VGHX_boreasHal INTERFACE STM32F413xx)
target_sources(STM32F413VGHX_boreasHal INTERFACE Startup/startup_stm32f413vghx.s)
target_link_libraries(STM32F413VGHX_boreasHal INTERFACE stm32f4_boreasHal)

add_library(STM32F413VHHX_boreasHal INTERFACE)
target_compile_definitions(STM32F413VHHX_boreasHal INTERFACE STM32F413xx)
target_sources(STM32F413VHHX_boreasHal INTERFACE Startup/startup_stm32f413vhhx.s)
target_link_libraries(STM32F413VHHX_boreasHal INTERFACE stm32f4_boreasHal)

add_library(STM32F413ZHTX_boreasHal INTERFACE)
target_compile_definitions(STM32F413ZHTX_boreasHal INTERFACE STM32F413xx)
target_sources(STM32F413ZHTX_boreasHal INTERFACE Startup/startup_stm32f413zhtx.s)
target_link_libraries(STM32F413ZHTX_boreasHal INTERFACE stm32f4_boreasHal)

add_subdirectory(Middlewares/ST/STM32_USB_Device_Library)
