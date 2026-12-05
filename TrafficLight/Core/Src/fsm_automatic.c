/*
 * fsm_automatic.c
 *
 *  Created on: Dec 5, 2026
 *      Author: HP
 */

#include "fsm_automatic.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"

// Arrow into manual mode: the lights stay as they are,
// the automatic timer stops, an old NEXT press is dropped
static void go_to_manual(int manual_status)
{
    timer_stop(TIMER_AUTO);
    button_flag[BUTTON_NEXT] = 0;
    status = manual_status;
}

void fsm_automatic_run(void)
{
    switch (status)
    {
    case AUTO_INIT:
        timer_set(TIMER_AUTO, time_green * 1000);
        status = AUTO_RED1_GREEN2;
        break;

    case AUTO_RED1_GREEN2:
        traffic_set(1, TRAFFIC_RED);
        traffic_set(2, TRAFFIC_GREEN);
        if (timer_flag[TIMER_AUTO] == 1)
        {
            timer_set(TIMER_AUTO, time_yellow * 1000);
            status = AUTO_RED1_YELLOW2;
        }
        if (button_flag[BUTTON_MODE] == 1)
        {
            button_flag[BUTTON_MODE] = 0;
            go_to_manual(MAN_RED1_GREEN2);
        }
        break;

    case AUTO_RED1_YELLOW2:
        traffic_set(1, TRAFFIC_RED);
        traffic_set(2, TRAFFIC_YELLOW);
        if (timer_flag[TIMER_AUTO] == 1)
        {
            timer_set(TIMER_AUTO, time_green * 1000);
            status = AUTO_GREEN1_RED2;
        }
        if (button_flag[BUTTON_MODE] == 1)
        {
            button_flag[BUTTON_MODE] = 0;
            go_to_manual(MAN_RED1_YELLOW2);
        }
        break;

    case AUTO_GREEN1_RED2:
        traffic_set(1, TRAFFIC_GREEN);
        traffic_set(2, TRAFFIC_RED);
        if (timer_flag[TIMER_AUTO] == 1)
        {
            timer_set(TIMER_AUTO, time_yellow * 1000);
            status = AUTO_YELLOW1_RED2;
        }
        if (button_flag[BUTTON_MODE] == 1)
        {
            button_flag[BUTTON_MODE] = 0;
            go_to_manual(MAN_GREEN1_RED2);
        }
        break;

    case AUTO_YELLOW1_RED2:
        traffic_set(1, TRAFFIC_YELLOW);
        traffic_set(2, TRAFFIC_RED);
        if (timer_flag[TIMER_AUTO] == 1)
        {
            timer_set(TIMER_AUTO, time_green * 1000);
            status = AUTO_RED1_GREEN2;
        }
        if (button_flag[BUTTON_MODE] == 1)
        {
            button_flag[BUTTON_MODE] = 0;
            go_to_manual(MAN_YELLOW1_RED2);
        }
        break;

    default:
        break;      // a state of another FSM: nothing to do
    }
}
