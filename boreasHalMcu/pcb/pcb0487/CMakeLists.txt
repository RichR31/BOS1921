message(STATUS "Adding PCB-0487")

add_library(pcb0487 INTERFACE)

target_link_libraries(pcb0487 INTERFACE STM32U585xx_boreasHal PCB_STM_COMMON stm32u5_touchSensingLibrary stm32u5_usbDeviceLibrary)
target_include_directories(pcb0487 INTERFACE inc src)
file(GLOB_RECURSE PCB0487_SOURCES src/*.c)
target_sources(pcb0487 INTERFACE ${PCB0487_SOURCES})
