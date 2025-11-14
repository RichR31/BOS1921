add_library(dk-core-examples INTERFACE)

target_sources(dk-core-examples INTERFACE
        applicationCommon/heartBeatRoutine.c
        applicationCommon/version.c
        applicationCommon/slotCard.c
        applicationCommon/syscalls.c
        applicationCommon/sysmem.c
        applicationCommon/hapticStudioImport.c
        applicationCommon/${MCU_ARCH}/main.c
        applicationCommon/${MCU_ARCH}/bootstrap.c
)

target_include_directories(dk-core-examples INTERFACE applicationCommon)
target_link_libraries(dk-core-examples INTERFACE boreasHalMcu bos-core-lib
        $<$<STREQUAL:${MCU_ARCH},cortex-m33>:pcb0305>
        $<$<STREQUAL:${MCU_ARCH},cortex-m4>:pcbNucleoF413zh>
        $<$<STREQUAL:${MCU_ARCH},cortex-m0>:pcbNucleoG071rb>
)

add_subdirectory(buttonHS)
add_subdirectory(automotiveGradeButton)
add_subdirectory(synthHS)
add_subdirectory(playbackHS)
add_subdirectory(fifoHS)

set(ALL_APPS ${ALL_APPS} PARENT_SCOPE)
add_custom_target(_BUILD_APPS_WITH_DK_CORE DEPENDS ${ALL_APPS_WITH_DK_CORE})
