message(STATUS "Adding PCB-NucleoF413ZH")

add_library(pcbNucleoF413zh INTERFACE)

target_link_libraries(pcbNucleoF413zh INTERFACE STM32F413VGHX_boreasHal PCB_STM_COMMON stm32f4_usbDeviceLibrary)
target_include_directories(pcbNucleoF413zh INTERFACE inc src)
target_compile_definitions(pcbNucleoF413zh INTERFACE HSE_VALUE=12000000)
target_sources(pcbNucleoF413zh INTERFACE src/stm32f4xx_it.c src/pcbNucleoF413zh.c)