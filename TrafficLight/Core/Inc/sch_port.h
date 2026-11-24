/*
 * sch_port.h
 *
 *  Created on: Nov 24, 2026
 *      Author: HP
 *
 */
#ifndef SCH_PORT_H
#define SCH_PORT_H

#include <stdint.h>
#include "main.h"

// Disable interrupts and return the previous interrupt state
static inline uint32_t SCH_Lock(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

// Restore the interrupt state saved by SCH_Lock()
static inline void SCH_Unlock(uint32_t primask)
{
    __set_PRIMASK(primask);
}

#endif /* SCH_PORT_H */
