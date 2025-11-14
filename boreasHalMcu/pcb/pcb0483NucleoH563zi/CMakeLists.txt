message(STATUS "Adding PCB-0483 NucleoH563ZI")

add_library(pcb0483NucleoH563zi INTERFACE)

target_link_libraries(pcb0483NucleoH563zi INTERFACE STM32H563XX_boreasHal PCB_STM_COMMON stm32h5_usbDeviceLibrary)
target_include_directories(pcb0483NucleoH563zi INTERFACE inc src)
target_sources(pcb0483NucleoH563zi INTERFACE src/stm32h5xx_it.c src/pcb0483NucleoH563zi.c)
