message(STATUS "Adding PCB-0273")

add_library(pcb0273 INTERFACE)

target_link_libraries(pcb0273 INTERFACE STM32F413VGHX_boreasHal PCB_STM_COMMON stm32f4_usbDeviceLibrary)
target_include_directories(pcb0273 INTERFACE inc src)
target_sources(pcb0273 INTERFACE src/stm32f4xx_it.c src/pcb0273.c)
