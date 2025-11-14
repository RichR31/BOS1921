function(ELF2HEX ELF_FILEPATH)
    string(REPLACE elf hex HEX_FILEPATH ${ELF_FILEPATH})
    add_custom_command(TARGET ${ELF_FILEPATH} POST_BUILD
            COMMAND ${CMAKE_OBJCOPY} -Oihex ${ELF_FILEPATH} ${HEX_FILEPATH}
            COMMENT "Building ${HEX_FILEPATH}")
endfunction()


function(ELF2BIN ELF_FILEPATH)
    string(REPLACE elf bin BIN_FILEPATH ${ELF_FILEPATH})

    add_custom_command(TARGET ${ELF_FILEPATH} POST_BUILD
            COMMAND ${CMAKE_OBJCOPY} -Obinary ${ELF_FILEPATH} ${BIN_FILEPATH}
            COMMENT "Building ${BIN_FILEPATH}")
endfunction()
