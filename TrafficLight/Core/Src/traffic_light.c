/*
 * traffic_light.c
 *
 *  Created on: Dec 5, 2026
 *      Author: HP
 */

#include "traffic_light.h"
#include "main.h"

// Each light has 2 pins, A and B. Combination table (A, B):
// off 00, yellow 01, green 10, red 11
void traffic_set(int road, int colour)
{
    GPIO_PinState a = GPIO_PIN_RESET;   // OFF or an unknown colour: 00
    GPIO_PinState b = GPIO_PIN_RESET;

    if (colour == TRAFFIC_RED)
    {
        a = GPIO_PIN_SET;
        b = GPIO_PIN_SET;
    }
    else if (colour == TRAFFIC_GREEN)
    {
        a = GPIO_PIN_SET;
        b = GPIO_PIN_RESET;
    }
    else if (colour == TRAFFIC_YELLOW)
    {
        a = GPIO_PIN_RESET;
        b = GPIO_PIN_SET;
    }

    if (road == 1)
    {
        HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, a);   // D3, PB3
        HAL_GPIO_WritePin(TL1_B_GPIO_Port, TL1_B_Pin, b);   // D4, PB5
    }
    else if (road == 2)
    {
        HAL_GPIO_WritePin(TL2_A_GPIO_Port, TL2_A_Pin, a);   // D5, PB4
        HAL_GPIO_WritePin(TL2_B_GPIO_Port, TL2_B_Pin, b);   // D6, PB10
    }
}
