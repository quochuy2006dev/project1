#ifndef liquidcrystal_i2c_H
#define liquidcrystal_i2c_H

#include "stm32f1xx_hal.h"
#include <stdint.h>

/* ====== PIN MAP PCF8574 ====== */
#define LCD_RS        0x01
#define LCD_RW        0x02
#define LCD_EN        0x04
#define LCD_BL        0x08

#define LCD_BACKLIGHT     LCD_BL
#define LCD_NOBACKLIGHT   0x00

/* ====== COMMAND ====== */
#define LCD_CLEARDISPLAY  0x01
#define LCD_RETURNHOME    0x02
#define LCD_ENTRYMODESET  0x04
#define LCD_DISPLAYCONTROL 0x08
#define LCD_CURSORSHIFT   0x10
#define LCD_FUNCTIONSET   0x20
#define LCD_SETDDRAMADDR  0x80

#define LCD_DISPLAYON     0x04
#define LCD_DISPLAYOFF    0x00
#define LCD_CURSORON      0x02
#define LCD_CURSOROFF     0x00
#define LCD_BLINKON       0x01
#define LCD_BLINKOFF      0x00

typedef struct {
    I2C_HandleTypeDef *i2c;
    uint8_t addr;
    uint8_t backlight;
} LCD_HandleTypeDef;

/* ====== API ====== */
void lcd_init(LCD_HandleTypeDef *lcd, I2C_HandleTypeDef *hi2c, uint8_t addr);
void lcd_send_cmd(LCD_HandleTypeDef *lcd, uint8_t cmd);
void lcd_send_data(LCD_HandleTypeDef *lcd, uint8_t data);

void lcd_clear(LCD_HandleTypeDef *lcd);
void lcd_printf(LCD_HandleTypeDef *lcd, const char *format, ...);

void lcd_set_cursor(LCD_HandleTypeDef *lcd, uint8_t row, uint8_t col);

void lcd_backlight_on(LCD_HandleTypeDef *lcd);
void lcd_backlight_off(LCD_HandleTypeDef *lcd);

#endif