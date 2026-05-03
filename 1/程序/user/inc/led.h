#ifndef _LED_H
#define _LED_H

#include "sys.h"

#define LED0 PCout(13)
#define LED1 PCout(13)
#define BUZZER_ON HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET)
#define BUZZER_OFF HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET)

void LED_Init(void);
void KEY_Init(void);
u8 KEY_Scan(u8 mode);

#endif
