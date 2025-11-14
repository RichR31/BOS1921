message(STATUS "Adding PCB-0323 NucleoU575ZI-Q")

add_library(pcb0323NucleoU575ziq INTERFACE)

target_link_libraries(pcb0323NucleoU575ziq INTERFACE STM32U575xx_boreasHal PCB_STM_COMMON stm32u5_usbDeviceLibrary)
target_include_directories(pcb0323NucleoU575ziq INTERFACE inc src)
target_sources(pcb0323NucleoU575ziq INTERFACE src/stm32u5xx_it.c src/pcb0323NucleoU575ziq.c)
