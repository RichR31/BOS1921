add_library(stm32f4_usbDeviceLibrary INTERFACE)

target_include_directories(stm32f4_usbDeviceLibrary INTERFACE
        Class/AUDIO/Inc
        Class/AUDIO_CDC_MSC/Inc
        Class/MSC/Inc
        Class/CDC/Inc
        Class/HID/Inc
        Core/Inc
        boreas
)

file(GLOB_RECURSE stm32f4_usbDeviceLibrary_SRC *.c)
target_sources(stm32f4_usbDeviceLibrary INTERFACE ${stm32f4_usbDeviceLibrary_SRC})
target_link_libraries(stm32f4_usbDeviceLibrary INTERFACE stm32_usbCommon)
