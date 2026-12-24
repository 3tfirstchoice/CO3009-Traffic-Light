/*
 * button.h
 *
 *  Created on: Dec 5, 2026
 *      Author: HP
 */

#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

typedef enum
{
    BUTTON_1 = 0,       // D7, PA8
    BUTTON_2,           // D8, PA9
    BUTTON_3,           // D9, PC7
    BUTTON_4,           // D10, PB6
    BUTTON_USER,        // blue USER button, PC13
    BUTTON_COUNT
} ButtonId;

// Set by button_run(); the FSM that uses an event clears the flag itself
extern uint8_t button_flag[BUTTON_COUNT];       // 1 = button was pressed
extern uint8_t button_long_flag[BUTTON_COUNT];  // 1 = held 1 s, then again every 250 ms while held
extern uint8_t button_short_flag[BUTTON_COUNT]; // 1 = released before a long press

// Scheduler task, every tick (10 ms): sample all buttons and debounce
void button_run(void);

#endif /* BUTTON_H */
