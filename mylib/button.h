#ifndef BUTTON_H
#define BUTTON_H

#include "main.h"

typedef struct
{
    uint8_t btn_current;
    uint8_t btn_last;
    uint8_t btn_filter;

    uint8_t is_debouncing;
    uint32_t time_debounce;

    uint8_t is_press_timeout;
    uint32_t time_start_press;

    GPIO_TypeDef *GPIOx;
    uint16_t GPIO_Pin;

} Button_Typedef;

void button_init(Button_Typedef *ButtonX, GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
void button_handle(Button_Typedef *ButtonX);

__weak void btn_pressing_callback(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
__weak void btn_release_callback(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
__weak void btn_press_short_callback(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
__weak void btn_press_timeout_callback(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);

#endif