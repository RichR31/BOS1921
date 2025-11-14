# Set the name of the target to be built
set(TARGET_NAME simplified-fifo.elf)

########################################################################################################################
# Create the target to build
########################################################################################################################
add_executable(${TARGET_NAME})
target_sources(${TARGET_NAME} PRIVATE
        ../common/bos1921Registers.c
        ../common/waveformGenerator.c
        ../common/bos1921.c
        main.c)
target_link_libraries(${TARGET_NAME} PRIVATE boreasUtils)
target_include_directories(${TARGET_NAME} PRIVATE ../common)


########################################################################################################################
# Following options are specific for the STM32U585 MCU that is on the BOS1921-Dev-Kit.
# If you build this example for a different MCU, you will have to replace these options and provide an implementation of the interface defined in ../common/simplifiedBsp.h
########################################################################################################################
if (COMPILE_FOR_DEVKIT)
    target_link_libraries(${TARGET_NAME} PRIVATE STM32U585xx_boreasHal)
    target_include_directories(${TARGET_NAME} PRIVATE ../../stm32)
    target_sources(${TARGET_NAME} PRIVATE
            ../common/simplifiedBsp_stm32u5.c
            ../../appExample/applicationCommon/syscalls.c
            ../../appExample/applicationCommon/sysmem.c
            ../common/stm32u5xx_it.c)
endif ()

########################################################################################################################
# Add the target to ALL_APPS for the root CMakeLists to include it in _BUILD_APPS target (to build all targets)
########################################################################################################################
list(APPEND ALL_APPS ${TARGET_NAME})
set(ALL_APPS ${ALL_APPS} PARENT_SCOPE)

ELF2BIN(${TARGET_NAME})
ELF2HEX(${TARGET_NAME})

target_link_options(${TARGET_NAME} PRIVATE -Wl,-gc-sections,--print-memory-usage,-Map=$<TARGET_FILE_DIR:${TARGET_NAME}>/${TARGET_NAME}.map,--no-warn-rwx-segment)