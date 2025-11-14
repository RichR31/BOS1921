add_library(stm32u5_usbDeviceLibrary INTERFACE)

target_include_directories(stm32u5_usbDeviceLibrary INTERFACE
        Class/AUDIO/Inc
        Class/AUDIO_CDC_MSC/Inc
        Class/MSC/Inc
        Class/CDC/Inc
        Class/HID/Inc
        Core/Inc
        boreas
)

file(GLOB_RECURSE stm32u5_usbDeviceLibrary_SRC *.c)
target_sources(stm32u5_usbDeviceLibrary INTERFACE ${stm32u5_usbDeviceLibrary_SRC})
target_link_libraries(stm32u5_usbDeviceLibrary INTERFACE stm32_usbCommon)