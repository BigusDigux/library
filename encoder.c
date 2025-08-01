#include "encoder.h"

void Encoder_Init(Encoder* enc, GPIO_TypeDef* A_port, uint16_t A_pin,
                  GPIO_TypeDef* B_port, uint16_t B_pin) {
    enc->pinA_port = A_port;
    enc->pinA = A_pin;
    enc->pinB_port = B_port;
    enc->pinB = B_pin;
    enc->count = 0;
}

void Encoder_Update(Encoder* enc) {
    GPIO_PinState A = HAL_GPIO_ReadPin(enc->pinA_port, enc->pinA);
    GPIO_PinState B = HAL_GPIO_ReadPin(enc->pinB_port, enc->pinB);

    if (A == GPIO_PIN_SET) {
        if (B == GPIO_PIN_RESET) enc->count++;  // Forward
        else enc->count--;                      // Backward
    } else {
        if (B == GPIO_PIN_SET) enc->count++;    // Forward
        else enc->count--;                      // Backward
    }
}

int32_t Encoder_GetCount(Encoder* enc) {
    return enc->count;
}

void Encoder_Reset(Encoder* enc) {
    enc->count = 0;
}
