message(STATUS "Adding PCB-NucleoG071RB")

add_library(pcbNucleoG071rb INTERFACE)

target_link_libraries(pcbNucleoG071rb INTERFACE STM32G071XX_boreasHal PCB_STM_COMMON)
target_include_directories(pcbNucleoG071rb INTERFACE inc src)
target_compile_definitions(pcbNucleoG071rb INTERFACE HSE_VALUE=12000000)
target_sources(pcbNucleoG071rb INTERFACE src/stm32g0xx_it.c src/pcbNucleoG071rb.c)