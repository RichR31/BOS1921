get_filename_component(TEST_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
set(MOCK_NAME)
set(SOURCE_NAME circularBuffer)
set(DEFINES)
set(LIB_NAME)

createTestTarget(${TEST_NAME} "${SOURCE_NAME}" "${MOCK_NAME}" "${LIB_NAME}" "${DEFINES}")