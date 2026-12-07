/*
 * button.c
 *
 *  Created on: Dec 5, 2026
 *      Author: HP
 */

#include "button.h"
#include "main.h"
#include "scheduler.h"

#define PRESSED_STATE     GPIO_PIN_RESET
#define NORMAL_STATE      GPIO_PIN_SET

#define LONG_PRESS_MS     1000
#define REPEAT_MS         250
#define LONG_PRESS_TICKS  (LONG_PRESS_MS / TICK_MS)
#define REPEAT_TICKS      (REPEAT_MS / TICK_MS)

uint8_t button_flag[BUTTON_COUNT];
uint8_t button_long_flag[BUTTON_COUNT];
uint8_t button_short_flag[BUTTON_COUNT];

static GPIO_TypeDef *const button_port[BUTTON_COUNT] =
{
    BTN_1_GPIO_Port, BTN_2_GPIO_Port, BTN_3_GPIO_Port, BTN_4_GPIO_Port, B1_GPIO_Port
};

static const uint16_t button_pin[BUTTON_COUNT] =
{
    BTN_1_Pin, BTN_2_Pin, BTN_3_Pin, BTN_4_Pin, B1_Pin
};

// Last three readings (KeyReg0 is the newest) and the debounced state (KeyReg3)
static GPIO_PinState KeyReg0[BUTTON_COUNT] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};
static GPIO_PinState KeyReg1[BUTTON_COUNT] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};
static GPIO_PinState KeyReg2[BUTTON_COUNT] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};
static GPIO_PinState KeyReg3[BUTTON_COUNT] = {NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE, NORMAL_STATE};

static uint16_t hold_ticks[BUTTON_COUNT];       // ticks held since the last press or long-press event
static uint8_t was_long[BUTTON_COUNT];          // 1 = this press became a long press

void button_run(void)
{
    for (int i = 0; i < BUTTON_COUNT; i++)
    {
        KeyReg2[i] = KeyReg1[i];
        KeyReg1[i] = KeyReg0[i];
        KeyReg0[i] = HAL_GPIO_ReadPin(button_port[i], button_pin[i]);

        // Accept a level only after three equal readings in a row (bounce is ignored)
        if (KeyReg0[i] != KeyReg1[i] || KeyReg1[i] != KeyReg2[i])
        {
            continue;
        }

        if (KeyReg2[i] != KeyReg3[i])                   // released <-> pressed
        {
            KeyReg3[i] = KeyReg2[i];
            hold_ticks[i] = 0;
            if (KeyReg3[i] == PRESSED_STATE)
            {
                button_flag[i] = 1;
                was_long[i] = 0;
            }
            else if (was_long[i] == 0)
            {
                button_short_flag[i] = 1;
            }
        }
        else if (KeyReg3[i] == PRESSED_STATE)           // still held
        {
            hold_ticks[i]++;
            if (hold_ticks[i] >= LONG_PRESS_TICKS)
            {
                button_long_flag[i] = 1;
                was_long[i] = 1;
                hold_ticks[i] = LONG_PRESS_TICKS - REPEAT_TICKS;  // next event after REPEAT_MS
            }
        }
    }
}
