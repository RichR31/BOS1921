add_library(stm32u5_touchSensingLibrary INTERFACE)
target_include_directories(stm32u5_touchSensingLibrary INTERFACE
        inc
        boreas
)
target_sources(stm32u5_touchSensingLibrary INTERFACE
        src/tsl.c
        src/tsl_acq.c
        src/tsl_acq_tsc.c
        src/tsl_dxs.c
        src/tsl_ecs.c
        src/tsl_filter.c
        src/tsl_globals.c
        src/tsl_linrot.c
        src/tsl_object.c
        src/tsl_time.c
        src/tsl_touchkey.c
        boreas/stm32u5LinearCapTouch.c
)