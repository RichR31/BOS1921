message(STATUS "Adding PCB-0305")

add_library(pcb0305 INTERFACE)

target_link_libraries(pcb0305 INTERFACE STM32U585xx_boreasHal PCB_STM_COMMON stm32u5_usbDeviceLibrary)
target_include_directories(pcb0305 INTERFACE inc src)
target_sources(pcb0305 INTERFACE src/stm32u5xx_it.c src/pcb0305.c)