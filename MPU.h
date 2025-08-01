#ifndef MPU_H
#define MPU_H

#include "stm32f1xx_hal.h"
#include <math.h>

extern I2C_HandleTypeDef *MPU_hi2c;

void MPU_Init(void);
void MPU_Offset(void);
int8_t MPU_Pitch(void);
int8_t MPU_Roll(void);
int8_t MPU_Yaw(void);

#endif
