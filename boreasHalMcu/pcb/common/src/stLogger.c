/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

/* Includes ------------------------------------------------------------------*/
#include <stdarg.h>
#include <stdio.h>

#include "boreasUtils/logger.h"

#define LOGGER_BUFFER_LENGTH (1500)

static char logBuffer[LOGGER_BUFFER_LENGTH];

const char* error = "ERROR";
const char* warn = "WARN";
const char* info = "INFO";
const char* debug = "DEBUG";
const char* defaultStr = " ";

static LogLevel currentLevel = LogLevel_Info;

void loggerInitSt(LogLevel level)
{
    logSetLevel(level);
}

void logSetLevel(LogLevel level)
{
    if (level < LogLevel_Length)
    {
        currentLevel = level;
    }
}

void logMessage(LogLevel level, const char* fmt, ...)
{
    if (level > currentLevel)
        return;

    va_list args;
    va_start(args, fmt);

    const char* logLevel;

    switch (level)
    {
        case LogLevel_Error:
            logLevel = error;
            break;
        case LogLevel_Warning:
            logLevel = warn;
            break;
        case LogLevel_Info:
            logLevel = info;
            break;
        case LogLevel_Debug:
            logLevel = debug;
            break;
        default:
            logLevel = defaultStr;
            break;
    }

    sprintf(logBuffer, "[%s]: %s \r\n", logLevel, fmt);

    vprintf(logBuffer, args);

    va_end(args);
}
