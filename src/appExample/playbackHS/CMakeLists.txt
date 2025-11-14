# Set the name of the target to be built
set(TARGET_NAME app-playbackHS.elf)

########################################################################################################################
# Create the target to build
########################################################################################################################
add_executable(${TARGET_NAME})
target_sources(${TARGET_NAME} PRIVATE
        ../applicationCommon/ramManager.c
        ../applicationCommon/hapticStudioImport.c
        application.c)

target_include_directories(${TARGET_NAME} PRIVATE dk-core-examples)
target_link_libraries(${TARGET_NAME} PRIVATE
        dk-core-examples
)

########################################################################################################################
# Add the target to ALL_APPS for the root CMakeLists to include it in _BUILD_APPS target (to build all targets)
list(APPEND ALL_APPS ${TARGET_NAME})
set(ALL_APPS ${ALL_APPS} PARENT_SCOPE)

list(APPEND ALL_APPS_WITH_DK_CORE ${TARGET_NAME})
set(ALL_APPS_WITH_DK_CORE ${ALL_APPS_WITH_DK_CORE} PARENT_SCOPE)

ELF2BIN(${TARGET_NAME})
ELF2HEX(${TARGET_NAME})

target_link_options(${TARGET_NAME} PRIVATE -Wl,-gc-sections,--print-memory-usage,-Map=$<TARGET_FILE_DIR:${TARGET_NAME}>/${TARGET_NAME}.map,--no-warn-rwx-segment)