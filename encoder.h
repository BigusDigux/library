#ifndef ENCODER_H
#define ENCODER_H

#include "stm32f1xx_hal.h"

typedef struct {
    volatile int32_t count;
    GPIO_TypeDef* pinA_port;
    uint16_t pinA;
    GPIO_TypeDef* pinB_port;
    uint16_t pinB;
} Encoder;

void Encoder_Init(Encoder* enc, GPIO_TypeDef* A_port, uint16_t A_pin,
                  GPIO_TypeDef* B_port, uint16_t B_pin);

void Encoder_Update(Encoder* enc);
int32_t Encoder_GetCount(Encoder* enc);
void Encoder_Reset(Encoder* enc);

#endif
