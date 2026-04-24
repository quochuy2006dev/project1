#include "button.h"

/* ===== CONFIG ===== */
#define DEBOUNCE_DELAY      20      // ms (gi?m t? 1000 xu?ng 30)
#define TIMEOUT_PRESS       1000    // ms (gi? nguyên 1s cho long press)

/* ===== WEAK CALLBACKS (m?c d?nh, user có th? override) ===== */
__weak void btn_pressing_callback(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    (void)GPIOx;
    (void)GPIO_Pin;
}

__weak void btn_release_callback(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    (void)GPIOx;
    (void)GPIO_Pin;
}

__weak void btn_press_short_callback(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    (void)GPIOx;
    (void)GPIO_Pin;
}

__weak void btn_press_timeout_callback(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    (void)GPIOx;
    (void)GPIO_Pin;
}

/* ================= INIT ================= */
void button_init(Button_Typedef *ButtonX, GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    ButtonX->GPIOx = GPIOx;
    ButtonX->GPIO_Pin = GPIO_Pin;

    ButtonX->btn_current = 1;      // gi? s? nút HIGH khi không nh?n
    ButtonX->btn_last = 1;
    ButtonX->btn_filter = 1;

    ButtonX->is_debouncing = 0;
    ButtonX->time_debounce = 0;

    ButtonX->is_press_timeout = 0;
    ButtonX->time_start_press = 0;
}

/* ================= HANDLE ================= */
void button_handle(Button_Typedef *ButtonX)
{
    uint8_t read = HAL_GPIO_ReadPin(ButtonX->GPIOx, ButtonX->GPIO_Pin);
    uint32_t current_tick = HAL_GetTick();

    /* ===== FILTER (phát hi?n thay d?i tr?ng thái) ===== */
    if (read != ButtonX->btn_filter)
    {
        ButtonX->btn_filter = read;
        ButtonX->is_debouncing = 1;
        ButtonX->time_debounce = current_tick;
    }

    /* ===== DEBOUNCE (ch? ?n d?nh) ===== */
    if (ButtonX->is_debouncing)
    {
        if ((current_tick - ButtonX->time_debounce) >= DEBOUNCE_DELAY)
        {
            ButtonX->is_debouncing = 0;
            ButtonX->btn_current = ButtonX->btn_filter;
        }
    }

    /* ===== PHÁT HI?N THAY Ð?I TR?NG THÁI ===== */
    if (ButtonX->btn_current != ButtonX->btn_last)
    {
        ButtonX->btn_last = ButtonX->btn_current;

        if (ButtonX->btn_current == 0)   // NH?N (LOW)
        {
            ButtonX->time_start_press = current_tick;
            ButtonX->is_press_timeout = 0;

            btn_pressing_callback(ButtonX->GPIOx, ButtonX->GPIO_Pin);
        }
        else   // NH? (HIGH)
        {
            btn_release_callback(ButtonX->GPIOx, ButtonX->GPIO_Pin);

            if (!ButtonX->is_press_timeout)
            {
                btn_press_short_callback(ButtonX->GPIOx, ButtonX->GPIO_Pin);
            }
        }
    }

    /* ===== PHÁT HI?N NH?N GI? (LONG PRESS) ===== */
    if (ButtonX->btn_current == 0)   // dang nh?n gi?
    {
        if (!ButtonX->is_press_timeout &&
            (current_tick - ButtonX->time_start_press) >= TIMEOUT_PRESS)
        {
            ButtonX->is_press_timeout = 1;
            btn_press_timeout_callback(ButtonX->GPIOx, ButtonX->GPIO_Pin);
        }
    }
}