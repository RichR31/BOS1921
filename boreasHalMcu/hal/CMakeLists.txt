
# project settings
project(boreasHalMcu C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 99)

add_library(boreasHalMcu INTERFACE)

target_include_directories(boreasHalMcu INTERFACE inc)
target_link_libraries(boreasHalMcu INTERFACE boreasUtils)
target_sources(boreasHalMcu INTERFACE
        src/drivers/button/button.c
        src/drivers/led/led.c
        src/drivers/led/rgbLed.c
)

add_subdirectory(src/st)


