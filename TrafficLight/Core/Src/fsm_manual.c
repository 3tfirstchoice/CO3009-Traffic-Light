/*
 * fsm_manual.c
 *
 *  Created on: Dec 5, 2026
 *      Author: HP
 */

#include "fsm_manual.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"

// Arrow into automatic mode: the lights stay as they are,
// the automatic timer starts again with the full time of that state
static void go_to_automatic(int auto_status, int seconds)
{
    timer_set(TIMER_AUTO, seconds * 1000);
    status = auto_status;
}

void fsm_manual_run(void)
{
    switch (status)
    {
    case MAN_RED1_GREEN2:
        traffic_set(1, TRAFFIC_RED);
        traffic_set(2, TRAFFIC_GREEN);
        if (button_flag[BUTTON_NEXT] == 1)
        {
            button_flag[BUTTON_NEXT] = 0;
            status = MAN_RED1_YELLOW2;
        }
        if (button_flag[BUTTON_MODE] == 1)
        {
            button_flag[BUTTON_MODE] = 0;
            go_to_automatic(AUTO_RED1_GREEN2, time_green);
        }
        break;

    case MAN_RED1_YELLOW2:
        traffic_set(1, TRAFFIC_RED);
        traffic_set(2, TRAFFIC_YELLOW);
        if (button_flag[BUTTON_NEXT] == 1)
        {
            button_flag[BUTTON_NEXT] = 0;
            status = MAN_GREEN1_RED2;
        }
        if (button_flag[BUTTON_MODE] == 1)
        {
            button_flag[BUTTON_MODE] = 0;
            go_to_automatic(AUTO_RED1_YELLOW2, time_yellow);
        }
        break;

    case MAN_GREEN1_RED2:
        traffic_set(1, TRAFFIC_GREEN);
        traffic_set(2, TRAFFIC_RED);
        if (button_flag[BUTTON_NEXT] == 1)
        {
            button_flag[BUTTON_NEXT] = 0;
            status = MAN_YELLOW1_RED2;
        }
        if (button_flag[BUTTON_MODE] == 1)
        {
            button_flag[BUTTON_MODE] = 0;
            go_to_automatic(AUTO_GREEN1_RED2, time_green);
        }
        break;

    case MAN_YELLOW1_RED2:
        traffic_set(1, TRAFFIC_YELLOW);
        traffic_set(2, TRAFFIC_RED);
        if (button_flag[BUTTON_NEXT] == 1)
        {
            button_flag[BUTTON_NEXT] = 0;
            status = MAN_RED1_GREEN2;
        }
        if (button_flag[BUTTON_MODE] == 1)
        {
            button_flag[BUTTON_MODE] = 0;
            go_to_automatic(AUTO_YELLOW1_RED2, time_yellow);
        }
        break;

    default:
        break;      // a state of another FSM: nothing to do
    }
}
