message(STATUS "Adding NUCLEO-H563ZI")

add_library(pcbNucleoH563zi INTERFACE)

target_link_libraries(pcbNucleoH563zi INTERFACE STM32H563XX_boreasHal PCB_STM_COMMON stm32h5_usbDeviceLibrary)
target_include_directories(pcbNucleoH563zi INTERFACE inc src)
target_sources(pcbNucleoH563zi INTERFACE src/stm32h5xx_it.c src/pcbNucleoH563zi.c)
