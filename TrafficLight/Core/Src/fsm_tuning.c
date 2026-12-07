/*
 * fsm_tuning.c
 *
 *  Created on: Dec 5, 2026
 *      Author: Gia Bao
 */

#include "fsm_tuning.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"

#define BLINK_MS    500
#define TIME_MIN    1
#define TIME_MAX    99

static int blink_on = 0;

static void blink(int colour)
{
    if (timer_flag[TIMER_BLINK] == 1)
    {
        blink_on = !blink_on;
        timer_set(TIMER_BLINK, BLINK_MS);
    }
    if (blink_on == 1)
    {
        traffic_set(1, colour);
        traffic_set(2, TRAFFIC_OFF);
    }
    else
    {
        traffic_set(1, TRAFFIC_OFF);
        traffic_set(2, colour);
    }
}

// BTN_3: press +1 s, hold -1 s
static int change_time(int value)
{
    if (button_short_flag[BUTTON_SET] == 1)
    {
        button_short_flag[BUTTON_SET] = 0;
        tune_message = TUNE_MSG_NONE;
        if (value < TIME_MAX)
        {
            value++;
        }
    }
    if (button_long_flag[BUTTON_SET] == 1)
    {
        button_long_flag[BUTTON_SET] = 0;
        tune_message = TUNE_MSG_NONE;
        if (value > TIME_MIN)
        {
            value--;
        }
    }
    return value;
}

// Keep the new times only if red = green + yellow
static void save_times(void)
{
    if (tune_red == tune_green + tune_yellow)
    {
        time_red = tune_red;
        time_green = tune_green;
        time_yellow = tune_yellow;
        tune_message = TUNE_MSG_SAVED;
    }
    else
    {
        tune_message = TUNE_MSG_ERROR;
    }
}

void fsm_tuning_run(void)
{
    switch (status)
    {
    case TUNE_INIT:
        tune_red = time_red;
        tune_green = time_green;
        tune_yellow = time_yellow;
        tune_message = TUNE_MSG_NONE;
        button_flag[BUTTON_NEXT] = 0;
        button_flag[BUTTON_SAVE] = 0;
        button_short_flag[BUTTON_SET] = 0;
        button_long_flag[BUTTON_SET] = 0;
        blink_on = 1;
        timer_set(TIMER_BLINK, BLINK_MS);
        status = TUNE_RED;
        break;

    case TUNE_RED:
        blink(TRAFFIC_RED);
        tune_red = change_time(tune_red);
        if (button_flag[BUTTON_NEXT] == 1)
        {
            button_flag[BUTTON_NEXT] = 0;
            status = TUNE_GREEN;
        }
        if (button_flag[BUTTON_SAVE] == 1)
        {
            button_flag[BUTTON_SAVE] = 0;
            save_times();
        }
        if (button_flag[BUTTON_MODE] == 1)
        {
            button_flag[BUTTON_MODE] = 0;
            timer_stop(TIMER_BLINK);
            status = AUTO_INIT;
        }
        break;

    case TUNE_GREEN:
        blink(TRAFFIC_GREEN);
        tune_green = change_time(tune_green);
        if (button_flag[BUTTON_NEXT] == 1)
        {
            button_flag[BUTTON_NEXT] = 0;
            status = TUNE_YELLOW;
        }
        if (button_flag[BUTTON_SAVE] == 1)
        {
            button_flag[BUTTON_SAVE] = 0;
            save_times();
        }
        if (button_flag[BUTTON_MODE] == 1)
        {
            button_flag[BUTTON_MODE] = 0;
            timer_stop(TIMER_BLINK);
            status = AUTO_INIT;
        }
        break;

    case TUNE_YELLOW:
        blink(TRAFFIC_YELLOW);
        tune_yellow = change_time(tune_yellow);
        if (button_flag[BUTTON_NEXT] == 1)
        {
            button_flag[BUTTON_NEXT] = 0;
            status = TUNE_RED;
        }
        if (button_flag[BUTTON_SAVE] == 1)
        {
            button_flag[BUTTON_SAVE] = 0;
            save_times();
        }
        if (button_flag[BUTTON_MODE] == 1)
        {
            button_flag[BUTTON_MODE] = 0;
            timer_stop(TIMER_BLINK);
            status = AUTO_INIT;
        }
        break;

    default:
        break;      // state of another FSM
    }
}
