message(STATUS "Adding PCB-0187")

add_library(pcb0187 INTERFACE)

target_link_libraries(pcb0187 INTERFACE STM32F413VGHX_boreasHal PCB_STM_COMMON stm32f4_usbDeviceLibrary)
target_include_directories(pcb0187 INTERFACE inc src)
target_compile_definitions(pcb0187 INTERFACE HSE_VALUE=12000000)
target_sources(pcb0187 INTERFACE src/stm32f4xx_it.c src/pcb0187.c)