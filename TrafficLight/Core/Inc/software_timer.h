/*
 * software_timer.h
 *
 *  Created on: Dec 2, 2026
 *      Author: HP
 */

#ifndef SOFTWARE_TIMER_H
#define SOFTWARE_TIMER_H

#include <stdint.h>


typedef enum
{
    TIMER_AUTO = 0,     // fsm_automatic: time left in the state
    TIMER_BLINK,        // fsm_tuning: yellow blink
    TIMER_COUNT
} TimerId;

// timer_flag[id] = 1 when timer id has expired
extern uint8_t timer_flag[TIMER_COUNT];


void timer_set(TimerId id, uint32_t duration_ms);


void timer_stop(TimerId id);


void timer_run(void);

#endif /* SOFTWARE_TIMER_H */
