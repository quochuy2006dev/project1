
#include "main.h"
#include "ds3231.h"
#ifdef __cplusplus
extern "C" {
#endif

I2C_HandleTypeDef *_ds3231_ui2c;

/* ================= INIT ================= */
void DS3231_Init(I2C_HandleTypeDef *hi2c)
{
    _ds3231_ui2c = hi2c;

    
}

/* ================= LOW LEVEL ================= */
void DS3231_SetRegByte(uint8_t regAddr, uint8_t val)
{
    uint8_t data[2] = {regAddr, val};
    HAL_I2C_Master_Transmit(_ds3231_ui2c, DS3231_I2C_ADDR << 1, data, 2, 100);
}

uint8_t DS3231_GetRegByte(uint8_t regAddr)
{
    uint8_t val;
    HAL_I2C_Master_Transmit(_ds3231_ui2c, DS3231_I2C_ADDR << 1, &regAddr, 1, 100);
    HAL_I2C_Master_Receive(_ds3231_ui2c, DS3231_I2C_ADDR << 1, &val, 1, 100);
    return val;
}

/* ================= BCD ================= */
uint8_t DS3231_DecodeBCD(uint8_t b)
{
    return ((b >> 4) * 10) + (b & 0x0F);
}

uint8_t DS3231_EncodeBCD(uint8_t d)
{
    return (d % 10 + ((d / 10) << 4));
}

/* ================= TIME GET ================= */
uint8_t DS3231_GetSecond(void)
{
    return DS3231_DecodeBCD(DS3231_GetRegByte(DS3231_REG_SECOND));
}

uint8_t DS3231_GetMinute(void)
{
    return DS3231_DecodeBCD(DS3231_GetRegByte(DS3231_REG_MINUTE));
}

uint8_t DS3231_GetHour(void)
{
    return DS3231_DecodeBCD(DS3231_GetRegByte(DS3231_REG_HOUR));
}

/* ===== FIX DAY (1–7) ===== */
uint8_t DS3231_GetDayOfWeek(void)
{
    return DS3231_DecodeBCD(DS3231_GetRegByte(DS3231_REG_DOW));
}

/* ================= FIX MONTH ================= */
uint8_t DS3231_GetMonth(void)
{
    return DS3231_DecodeBCD(DS3231_GetRegByte(DS3231_REG_MONTH) & 0x7F);
}

uint8_t DS3231_GetDate(void)
{
    return DS3231_DecodeBCD(DS3231_GetRegByte(DS3231_REG_DATE));
}

uint16_t DS3231_GetYear(void)
{
    return 2000 + DS3231_DecodeBCD(DS3231_GetRegByte(DS3231_REG_YEAR));
}

/* ================= TIME SET ================= */
void DS3231_SetSecond(uint8_t s)
{
    DS3231_SetRegByte(DS3231_REG_SECOND, DS3231_EncodeBCD(s));
}

void DS3231_SetMinute(uint8_t m)
{
    DS3231_SetRegByte(DS3231_REG_MINUTE, DS3231_EncodeBCD(m));
}

void DS3231_SetHour(uint8_t h)
{
    DS3231_SetRegByte(DS3231_REG_HOUR, DS3231_EncodeBCD(h));
}

/* ===== FIX DAY SET ===== */
void DS3231_SetDayOfWeek(uint8_t day)
{
    DS3231_SetRegByte(DS3231_REG_DOW, DS3231_EncodeBCD(day)); // 1–7
}

void DS3231_SetDate(uint8_t d)
{
    DS3231_SetRegByte(DS3231_REG_DATE, DS3231_EncodeBCD(d));
}

/* ===== FIX MONTH WRITE ===== */
void DS3231_SetMonth(uint8_t m)
{
    uint8_t century = DS3231_GetRegByte(DS3231_REG_MONTH) & 0x80;
    DS3231_SetRegByte(DS3231_REG_MONTH, (DS3231_EncodeBCD(m) & 0x7F) | century);
}

void DS3231_SetYear(uint16_t y)
{
    DS3231_SetRegByte(DS3231_REG_YEAR, DS3231_EncodeBCD(y % 100));
}

/* ================= FULL TIME ================= */
void DS3231_SetFullTime(uint8_t h, uint8_t m, uint8_t s)
{
    DS3231_SetHour(h);
    DS3231_SetMinute(m);
    DS3231_SetSecond(s);
}

void DS3231_SetFullDate(uint8_t d, uint8_t m, uint8_t dow, uint16_t y)
{
    DS3231_SetDate(d);
    DS3231_SetMonth(m);
    DS3231_SetDayOfWeek(dow);
    DS3231_SetYear(y);
}

/* ================= GET FULL TIME ================= */
void DS3231_SetTimeStruct(DS3231_Time *t)
{
    DS3231_SetSecond(t->second);
    DS3231_SetMinute(t->minute);
    DS3231_SetHour(t->hour);
    DS3231_SetDate(t->date);
    DS3231_SetMonth(t->month);
    DS3231_SetYear(t->year);
}
void DS3231_GetTime(DS3231_Time *t)
{
    t->second = DS3231_GetSecond();
    t->minute = DS3231_GetMinute();
    t->hour   = DS3231_GetHour();

    t->day    = DS3231_GetDayOfWeek();   // FIX HERE

    t->date   = DS3231_GetDate();
    t->month  = DS3231_GetMonth();
    t->year   = DS3231_GetYear();
}
char* getdayofweek(DS3231_Time *dt)
{
    int d = dt->date;
    int m = dt->month;
    int y = dt->year;

    if (m < 3)
    {
        m += 12;
        y -= 1;
    }

    int K = y % 100;
    int J = y / 100;

    int h = (d + (13*(m+1))/5 + K + K/4 + J/4 + 5*J) % 7;

    switch(h)
    {
        case 0: return "T7";
        case 1: return "CN";
        case 2: return "T2";
        case 3: return "T3";
        case 4: return "T4";
        case 5: return "T5";
        case 6: return "T6";
        default: return "--";
    }
}
/* ================= TEMPERATURE ================= */
float DS3231_GetTemperature(void)
{
    int8_t msb = DS3231_GetRegByte(DS3231_TEMP_MSB);
    uint8_t lsb = DS3231_GetRegByte(DS3231_TEMP_LSB);

    return msb + ((lsb >> 6) * 0.25f);
}

#ifdef __cplusplus
}
#endif