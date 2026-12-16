/*
 * buzzer.c
 *
 *  Created on: Nov 28, 2026
 *      Author: DELL
 */

#include "buzzer.h"

void Beep(uint8_t n, uint16_t ms)
{
    for (uint8_t i = 0; i < n; i++)
    {
        HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_SET);
        HAL_Delay(ms);
        HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_RESET);
        HAL_Delay(100);
    }
}
