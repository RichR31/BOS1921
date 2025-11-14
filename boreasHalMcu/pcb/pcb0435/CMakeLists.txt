message(STATUS "Adding PCB-0435")

add_library(pcb0435 INTERFACE)

target_link_libraries(pcb0435 INTERFACE STM32U585xx_boreasHal PCB_STM_COMMON stm32u5_usbDeviceLibrary)
target_include_directories(pcb0435 INTERFACE inc src)
target_sources(pcb0435 INTERFACE src/stm32u5xx_it.c src/pcb0435.c)
