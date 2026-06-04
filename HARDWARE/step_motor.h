#ifndef __STEP_MOTOR_H
#define __STEP_MOTOR_H

#include "stm32f10x.h"
#include "sys.h"

#define ENA_Plus PAout(5);
#define DIR_Plus PAout(7);


void step_motor_Init(void);
void  step_motor_DIR(u8 dir);


#endif
