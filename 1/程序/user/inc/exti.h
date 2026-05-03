#ifndef _EXTI_H
#define _EXTI_H

#include "sys.h"

#define KEY0 GPIO_PIN_SET
#define KEY1 GPIO_PIN_SET
#define WK_UP HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0)

#define KEY0_PRES 1
#define KEY1_PRES 2
#define KEY2_PRES 3
#define WKUP_PRES 4

void EXTI_Init(void);

#endif
