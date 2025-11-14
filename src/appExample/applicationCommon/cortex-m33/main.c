/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include <assert.h>
#include <bos-core/driver/bos1921.h>
#include <stdbool.h>
#include <stdio.h>

#include "../application.h"
#include "../heartBeatRoutine.h"
#include "../version.h"
#include "pcb0305.h"

int main(void)
{
    versionInitVersionNumber();
    bool res = pcb0305Init();
    res = res && applicationBootStrap();

    if (!res)
    {
        assert(res);
        while (true)
        {
            // Do nothing
        }
    }

    while (true)
    {
        buttonRoutine();
        bos1921Routine();
        heartBeatRoutine();
    }
}

#ifdef USE_FULL_ASSERT

/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param  file: pointer to the source file name
 * @param  line: assert_param error line source number
 * @retval None
 */
void assert_failed(uint8_t* file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    // User can add his own implementation to report the file name and line number,
    printf("Wrong parameters value: file %s on line %ld\r\n", file, line);
    /* USER CODE END 6 */

    while (1)
        ;
}

#endif /* USE_FULL_ASSERT */
