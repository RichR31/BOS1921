add_library(stm32h5_usbDeviceLibrary INTERFACE)

target_include_directories(stm32h5_usbDeviceLibrary INTERFACE
        Class/AUDIO/Inc
        Class/AUDIO_CDC_MSC/Inc
        Class/MSC/Inc
        Class/CDC/Inc
        Class/HID/Inc
        Core/Inc
        boreas
)

file(GLOB_RECURSE stm32h5_usbDeviceLibrary_SRC *.c)
target_sources(stm32h5_usbDeviceLibrary INTERFACE ${stm32h5_usbDeviceLibrary_SRC})
target_link_libraries(stm32h5_usbDeviceLibrary INTERFACE stm32_usbCommon)