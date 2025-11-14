
add_library(stm32_usbCommon INTERFACE)
target_include_directories(stm32_usbCommon INTERFACE
        include
)
file(GLOB_RECURSE stm32_usbCommon_SRC src/*.c)
target_sources(stm32_usbCommon INTERFACE ${stm32_usbCommon_SRC})