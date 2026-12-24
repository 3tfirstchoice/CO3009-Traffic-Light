/*
 * fsm_manual.c
 *
 *  Created on: Dec 5, 2026
 *      Author: HP
 */

#include "fsm_manual.h"
#include "global.h"
#include "button.h"
#include "traffic_light.h"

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
            status = TUNE_INIT;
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
            status = TUNE_INIT;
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
            status = TUNE_INIT;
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
            status = TUNE_INIT;
        }
        break;

    default:
        break;      // state of another FSM
    }
}
