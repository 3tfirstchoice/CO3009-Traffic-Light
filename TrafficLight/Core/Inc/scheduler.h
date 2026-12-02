/*
 * scheduler.h
 *
 *  Created on: Nov 24, 2026
 *      Author: HP
 *
 */
#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>

#define SCH_MAX_TASKS 40 // maximum number of tasks in the list
#define NO_TASK_ID 0u    // reserved ID meaning no task
#define TICK_MS 10u      // timer interrupt period

void SCH_Init(void);
void SCH_Update(void);         // call in the timer ISR
void SCH_Dispatch_Tasks(void); // call in while(1) of main()
// DELAY, PERIOD in ticks; PERIOD = 0 -> one-shot task
uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t SCH_Delete_Task(uint32_t taskID); // 1 = deleted, 0 = not found

#endif /* SCHEDULER_H */
