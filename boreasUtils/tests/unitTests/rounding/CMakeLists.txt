get_filename_component(TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
set(SOURCE_NAME rounding)
set(DEFINES)
set(LIB_NAME boreasUtils)

createTestTarget(${TEST_NAME} "${SOURCE_NAME}" "${MOCK_NAME}" "${LIB_NAME}" "${DEFINES}")
