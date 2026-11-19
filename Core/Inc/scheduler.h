/*
 * scheduler.h
 *
 *  Created on: Nov 12, 2026
 *      Author: admin
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>
#include "main.h"

#define SCH_MAX_TASKS   40
#define NO_TASK_ID      0u
#define TICK_MS         10u     /* chu kỳ ngắt timer (ms) */

#define RETURN_ERROR    0
#define RETURN_NORMAL   1

#define ERROR_SCH_TOO_MANY_TASKS      1
#define ERROR_SCH_CANNOT_DELETE_TASK  2

extern uint8_t Error_code_G;

typedef struct {
    void (*pTask)(void);
    uint32_t Delay;
    uint32_t Period;
    uint32_t TaskID;
    uint8_t  RunMe;
} sTask;


void     SCH_Init(void);
void     SCH_Update(void);
void     SCH_Dispatch_Tasks(void);
/* DELAY, PERIOD tính bằng tick; PERIOD = 0 -> tác vụ chạy một lần */

uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t Delay, uint32_t Period);
uint8_t SCH_Delete_Task(uint32_t taskID);

uint32_t get_time(void);

void     SCH_Report_Status(void);
void     SCH_Go_To_Sleep(void);
#endif /* INC_SCHEDULER_H_ */
