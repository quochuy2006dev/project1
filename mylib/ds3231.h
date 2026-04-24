#ifndef DS3231_FOR_STM32_HAL_H
#define DS3231_FOR_STM32_HAL_H

#include "stm32f1xx_hal.h"   
#include "main.h"
#ifdef __cplusplus
extern "C" {
#endif

/* ================= ADDRESS ================= */
#define DS3231_I2C_ADDR  0x68

/* ================= REGISTERS ================= */
#define DS3231_REG_SECOND   0x00
#define DS3231_REG_MINUTE   0x01
#define DS3231_REG_HOUR     0x02
#define DS3231_REG_DOW      0x03
#define DS3231_REG_DATE     0x04
#define DS3231_REG_MONTH    0x05
#define DS3231_REG_YEAR     0x06

#define DS3231_REG_CONTROL   0x0E
#define DS3231_REG_STATUS    0x0F

#define DS3231_TEMP_MSB      0x11
#define DS3231_TEMP_LSB      0x12

/* ================= CONTROL BITS ================= */
#define DS3231_A1IE   0
#define DS3231_A2IE   1
#define DS3231_INTCN  2
#define DS3231_RS1    3
#define DS3231_RS2    4
#define DS3231_BBSQW  6
#define DS3231_EOSC   7

#define DS3231_A1F    0
#define DS3231_A2F    1
#define DS3231_EN32KHZ 3
#define DS3231_OSF    7

#define DS3231_DYDT   6
#define DS3231_AXMY   7

/* ================= STATE ================= */
typedef enum {
    DS3231_DISABLED = 0,
    DS3231_ENABLED  = 1
} DS3231_State;

/* ================= TIME STRUCT ================= */
typedef struct {
    uint8_t second;
    uint8_t minute;
    uint8_t hour;

    uint8_t day;     // 1 - 7
    uint8_t date;
    uint8_t month;
    uint16_t year;
} DS3231_Time;

/* ================= INIT ================= */
void DS3231_Init(I2C_HandleTypeDef *hi2c);

/* ================= TIME ================= */
void DS3231_SetTimeStruct(DS3231_Time *t);
void DS3231_GetTime(DS3231_Time *t);

void DS3231_SetSecond(uint8_t s);
void DS3231_SetMinute(uint8_t m);
void DS3231_SetHour(uint8_t h);

void DS3231_SetDate(uint8_t d);
void DS3231_SetMonth(uint8_t m);
void DS3231_SetYear(uint16_t y);
void DS3231_SetDayOfWeek(uint8_t day);

void DS3231_SetFullTime(uint8_t h, uint8_t m, uint8_t s);
void DS3231_SetFullDate(uint8_t d, uint8_t m, uint8_t dow, uint16_t y);

/* ================= TEMPERATURE ================= */
float DS3231_GetTemperature(void);

/* ================= LOW LEVEL ================= */
uint8_t DS3231_GetRegByte(uint8_t regAddr);
void DS3231_SetRegByte(uint8_t regAddr, uint8_t val);

/* ================= BCD ================= */
uint8_t DS3231_DecodeBCD(uint8_t b);
uint8_t DS3231_EncodeBCD(uint8_t d);

char* getdayofweek(DS3231_Time *dt);

#ifdef __cplusplus
}
#endif

#endif