#include "liquidcrystal_i2c.h"

/* ====== LOW LEVEL ====== */
static void lcd_write(LCD_HandleTypeDef *lcd, uint8_t data)
{
    HAL_I2C_Master_Transmit(lcd->i2c, lcd->addr, &data, 1, 100);
}

static void lcd_pulse(LCD_HandleTypeDef *lcd, uint8_t data)
{
    lcd_write(lcd, data | LCD_EN);
    HAL_Delay(1);
    lcd_write(lcd, data & ~LCD_EN);
    HAL_Delay(1);
}

static void lcd_send4bit(LCD_HandleTypeDef *lcd, uint8_t data)
{
    lcd_write(lcd, data);
    lcd_pulse(lcd, data);
}

/* ====== COMMAND ====== */
void lcd_send_cmd(LCD_HandleTypeDef *lcd, uint8_t cmd)
{
    uint8_t high = cmd & 0xF0;
    uint8_t low  = (cmd << 4) & 0xF0;

    lcd_send4bit(lcd, high | lcd->backlight);
    lcd_send4bit(lcd, low  | lcd->backlight);
}

/* ====== DATA ====== */
void lcd_send_data(LCD_HandleTypeDef *lcd, uint8_t data)
{
    uint8_t high = data & 0xF0;
    uint8_t low  = (data << 4) & 0xF0;

    lcd_send4bit(lcd, high | LCD_RS | lcd->backlight);
    lcd_send4bit(lcd, low  | LCD_RS | lcd->backlight);
}

/* ====== INIT ====== */
void lcd_init(LCD_HandleTypeDef *lcd, I2C_HandleTypeDef *hi2c, uint8_t addr)
{
    lcd->i2c = hi2c;
    lcd->addr = addr << 1;
    lcd->backlight = LCD_BACKLIGHT;

    HAL_Delay(50);

    /* reset sequence */
    lcd_send4bit(lcd, 0x30);
    HAL_Delay(5);
    lcd_send4bit(lcd, 0x30);
    HAL_Delay(1);
    lcd_send4bit(lcd, 0x30);
    HAL_Delay(10);

    lcd_send4bit(lcd, 0x20); // 4-bit mode
    HAL_Delay(10);

    lcd_send_cmd(lcd, LCD_FUNCTIONSET | 0x08); // 2 line
    lcd_send_cmd(lcd, LCD_DISPLAYCONTROL | LCD_DISPLAYON);
    lcd_send_cmd(lcd, LCD_CLEARDISPLAY);
    HAL_Delay(2);
    lcd_send_cmd(lcd, LCD_ENTRYMODESET | 0x02);
}

/* ====== BASIC ====== */
void lcd_clear(LCD_HandleTypeDef *lcd)
{
    lcd_send_cmd(lcd, LCD_CLEARDISPLAY);
    HAL_Delay(2);
}

#include <stdio.h>
#include <stdarg.h>

void lcd_printf(LCD_HandleTypeDef *lcd, const char *format, ...)
{
    char buffer[32];
    va_list args;

    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

//    lcd_send_cmd(lcd, LCD_CLEARDISPLAY); // optional
//    HAL_Delay(2);

    for (int i = 0; buffer[i] != '\0'; i++)
    {
        lcd_send_data(lcd, buffer[i]);
    }
}

/* ====== CURSOR ====== */
void lcd_set_cursor(LCD_HandleTypeDef *lcd, uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0) ? 0x80 + col : 0xC0 + col;
    lcd_send_cmd(lcd, addr);
}

/* ====== BACKLIGHT ====== */
void lcd_backlight_on(LCD_HandleTypeDef *lcd)
{
    lcd->backlight = LCD_BACKLIGHT;
}

void lcd_backlight_off(LCD_HandleTypeDef *lcd)
{
    lcd->backlight = LCD_NOBACKLIGHT;
}