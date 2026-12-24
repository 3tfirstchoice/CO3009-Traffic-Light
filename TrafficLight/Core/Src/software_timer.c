/*
 * software_timer.c
 *
 *  Created on: Dec 2, 2026
 *      Author: HP
 */

#include "software_timer.h"
#include "scheduler.h"

uint8_t timer_flag[TIMER_COUNT];
static uint32_t timer_counter[TIMER_COUNT];   // ticks left, 0 = not running

void timer_set(TimerId id, uint32_t duration_ms)
{
    if (id >= TIMER_COUNT)
    {
        return;
    }
    timer_counter[id] = duration_ms / TICK_MS;
    timer_flag[id] = 0;
}

void timer_stop(TimerId id)
{
    if (id >= TIMER_COUNT)
    {
        return;
    }
    timer_counter[id] = 0;
    timer_flag[id] = 0;
}

void timer_run(void)
{
    for (int i = 0; i < TIMER_COUNT; i++)
    {
        if (timer_counter[i] > 0)
        {
            timer_counter[i]--;
            if (timer_counter[i] == 0)
            {
                timer_flag[i] = 1;
            }
        }
    }
}
