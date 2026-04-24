/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
#include "ds3231.h"
#include "button.h"
#include "liquidcrystal_i2c.h"
 #include <string.h>  
#include <stdio.h>
#include <stdlib.h>
 #define I2C_LCD 0x27
 
DS3231_Time dt;
DS3231_Time edit_dt;
DS3231_Time alarm_dt;

uint8_t alarm_enable=0;

LCD_HandleTypeDef lcd;

Button_Typedef btn_oke,btn_down,btn_up;

typedef enum {
    MODE_NORMAL,
    MODE_SET_CLOCK,
    MODE_SET_ALARM
} Mode;

volatile Mode mode = MODE_NORMAL;

typedef enum 
{
    NORMAL_STATE = 0,
    SETTING_MINUTE_STATE,
    SETTING_HOUR_STATE,
    SETTING_DATE_STATE,
    SETTING_MONTH_STATE,
    SETTING_YEAR_STATE,
		ALARM_SET_MUNITE,
	  ALARM_SET_HOUR
	  
} ClockState;
 volatile ClockState state= NORMAL_STATE;


void increase_time(DS3231_Time *t_ptr)
{
    if (state == SETTING_MINUTE_STATE || state == ALARM_SET_MUNITE) 
        t_ptr->minute = (t_ptr->minute + 1) % 60;
    
    else if (state == SETTING_HOUR_STATE || state == ALARM_SET_HOUR)
        t_ptr->hour = (t_ptr->hour + 1) % 24;
    else if (state == SETTING_DATE_STATE)
        t_ptr->date = (t_ptr->date % 31) + 1;
    else if (state == SETTING_MONTH_STATE)
        t_ptr->month = (t_ptr->month % 12) + 1;
    else if (state == SETTING_YEAR_STATE)
        t_ptr->year++;
}

void decrease_time(DS3231_Time *t_ptr)
{
    if (state == SETTING_MINUTE_STATE ||  state == ALARM_SET_MUNITE) 
        t_ptr->minute = (t_ptr->minute == 0) ? 59 : t_ptr->minute - 1;
    else if (state == SETTING_HOUR_STATE || state == ALARM_SET_HOUR)
        t_ptr->hour = (t_ptr->hour == 0) ? 23 : t_ptr->hour - 1;
    else if (state == SETTING_DATE_STATE )
        t_ptr->date = (t_ptr->date == 1) ? 31 : t_ptr->date - 1;
    else if (state == SETTING_MONTH_STATE )
        t_ptr->month = (t_ptr->month == 1) ? 12 : t_ptr->month - 1;
    else if (state == SETTING_YEAR_STATE )
        t_ptr->year--;
}
void Setting_time(void)
{
    lcd_set_cursor(&lcd, 0, 0);
    switch(state)
    {
        case NORMAL_STATE:         lcd_printf(&lcd, "Mode: NM        "); break;
        case SETTING_MINUTE_STATE: lcd_printf(&lcd, "Set: Minute    "); break;
        case SETTING_HOUR_STATE:   lcd_printf(&lcd, "Set: Hour      "); break;
        case SETTING_DATE_STATE:   lcd_printf(&lcd, "Set: Date      "); break;
        case SETTING_MONTH_STATE:  lcd_printf(&lcd, "Set: Month     "); break;
        case SETTING_YEAR_STATE:   lcd_printf(&lcd, "Set: Year      "); break;
        
        case ALARM_SET_MUNITE:     lcd_printf(&lcd, "AL: Set Minute "); break;
       
        case ALARM_SET_HOUR:       lcd_printf(&lcd, "AL: Set Hour   "); break;
        
    }
}
void btn_pressing_callback(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{   
}
void btn_release_callback(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
}
void btn_press_short_callback(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin) // nhan nha
{
    if(GPIO_Pin == GPIO_PIN_1) 
		{
        if (state < SETTING_YEAR_STATE) 
        {
            state++;
            if (state > SETTING_YEAR_STATE) {
                state = NORMAL_STATE;
							  mode = MODE_NORMAL;
                DS3231_SetTimeStruct(&dt); 
                lcd_clear(&lcd);
            }
        }
        
        else 
        {
            state++;
            if (state > ALARM_SET_HOUR) {
                state = NORMAL_STATE;
							   mode = MODE_NORMAL;
                lcd_clear(&lcd);
              
            }
        }
    }
    else if (GPIO_Pin == GPIO_PIN_2) // Nút UP
    {
        if (state >= ALARM_SET_MUNITE) increase_time(&alarm_dt);
        else if (state != NORMAL_STATE) increase_time(&dt);
    }
    else if (GPIO_Pin == GPIO_PIN_0) // Nút DOWN
    {
        if (state >= ALARM_SET_MUNITE) decrease_time(&alarm_dt);
        else if (state != NORMAL_STATE) decrease_time(&dt);
    }
}
void btn_press_timeout_callback(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin) 
{
    if(GPIO_Pin == GPIO_PIN_1) 
    {
				alarm_dt=dt;
        state = ALARM_SET_MUNITE; 
			  mode = MODE_SET_ALARM;
        lcd_clear(&lcd);
    }
}
void time_update()// in man hinh lcd
{
    static uint32_t t_update = 0;

    if (HAL_GetTick() - t_update >= 500)
    {
        t_update = HAL_GetTick();

        if(mode == MODE_NORMAL)
				{
						DS3231_GetTime(&dt);
				}

        // ===== TIME =====
        lcd_set_cursor(&lcd, 0, 0);
        lcd_printf(&lcd, "%02d:%02d:%02d", dt.hour, dt.minute, dt.second);

        // ===== TEMP =====
        float temp = DS3231_GetTemperature();
        lcd_set_cursor(&lcd, 0, 10);
        lcd_printf(&lcd, "%5.2fC", temp);

        // ===== DAY =====
        lcd_set_cursor(&lcd, 1, 0);
        lcd_printf(&lcd, "%s", getdayofweek(&dt));

        // ===== DATE =====
        lcd_set_cursor(&lcd, 1, 3);
        lcd_printf(&lcd, "%02d/%02d/%04d", dt.date, dt.month, dt.year);
    }
}
void check_alarm()
{
    

    if (dt.hour == alarm_dt.hour && dt.minute == alarm_dt.minute)
    {
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, GPIO_PIN_RESET);
    }
}
void uart_show()
{
    static uint32_t t_uart = 0;
    
    if(state == NORMAL_STATE)
    {
        if(HAL_GetTick() - t_uart >= 1000)
        {
            t_uart = HAL_GetTick();
            char buff[50];
            sprintf(buff, "Time: %02d:%02d:%02d\r\n", dt.hour, dt.minute, dt.second);
            HAL_UART_Transmit(&huart1, (uint8_t*)buff, strlen(buff), 100);
        }
    }
}
uint8_t rx_data;          
char rx_buffer[20];      
uint8_t rx_index = 0;     





void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART1)
    {
        
        if(rx_data == '\r' || rx_data == '\n')
        {
            HAL_UART_Receive_IT(&huart1, &rx_data, 1);
            return;
        }

        switch(rx_data)
        {
            case 'C': case 'c': 
                mode = MODE_SET_CLOCK;
                DS3231_GetTime(&dt);
                state = SETTING_MINUTE_STATE;
                lcd_clear(&lcd);
                break;

            case 'A': case 'a': 
                mode = MODE_SET_ALARM;
                DS3231_GetTime(&dt);
                alarm_dt = dt;
                state = ALARM_SET_MUNITE;
                lcd_clear(&lcd);
                break;

            case 'N': case 'n': 
                if(mode == MODE_SET_CLOCK) {
                    if (state < SETTING_YEAR_STATE) state++;
                    else state = SETTING_MINUTE_STATE;
                } else if(mode == MODE_SET_ALARM) {
                    if (state == ALARM_SET_MUNITE) state = ALARM_SET_HOUR;
                    else state = ALARM_SET_MUNITE;
                }
                lcd_clear(&lcd);
                break;

            case '+': 
            case '-':
                if (mode == MODE_SET_CLOCK) {
                    if(rx_data == '+') increase_time(&dt);
                    else decrease_time(&dt);
                } else if (mode == MODE_SET_ALARM) {
                    if(rx_data == '+') increase_time(&alarm_dt);
                    else decrease_time(&alarm_dt);
                }
                break;

            case 'O': case 'o': 
                if(mode == MODE_SET_CLOCK) {
                    DS3231_SetTimeStruct(&dt);
                }
                mode = MODE_NORMAL;
                state = NORMAL_STATE;
                lcd_clear(&lcd);
                break;
        }

        HAL_UART_Receive_IT(&huart1, &rx_data, 1);
    }
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
	lcd_init(&lcd,&hi2c1,I2C_LCD);
	
	button_init(&btn_down,GPIOA,GPIO_PIN_0);
	button_init(&btn_oke,GPIOA,GPIO_PIN_1);
	button_init(&btn_up,GPIOA,GPIO_PIN_2);
	
	HAL_UART_Receive_IT(&huart1,&rx_data,1);
	
	DS3231_Init(&hi2c1);
	dt.second=30;  
	dt.minute=31;
	dt.hour=9;
	dt.date=23;
	dt.month=4;
	dt.year=2026;
	DS3231_SetTimeStruct(&dt);
	
	
	

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		button_handle(&btn_down);
        button_handle(&btn_oke);
        button_handle(&btn_up);
        
       
        if (state == NORMAL_STATE && mode == MODE_NORMAL) 
        {
            time_update();
            check_alarm(); 
					
            uart_show();
					
        } 
      
        else 
        {
            static uint32_t t_edit = 0;
          
            if(HAL_GetTick() - t_edit > 200) {
                t_edit = HAL_GetTick();
                
               
                Setting_time(); 
                
               
                lcd_set_cursor(&lcd, 1, 0);
                if(state >= ALARM_SET_MUNITE)
                    lcd_printf(&lcd, "AL: %02d:%02d      ", alarm_dt.hour, alarm_dt.minute);
                else
                    lcd_printf(&lcd, "%02d:%02d %02d/%02d/%04d", dt.hour, dt.minute, dt.date, dt.month, dt.year);
            }
        }

		}
	
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL16;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 50000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 9600;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13|GPIO_PIN_14, GPIO_PIN_RESET);

  /*Configure GPIO pins : PC13 PC14 */
  GPIO_InitStruct.Pin = GPIO_PIN_13|GPIO_PIN_14;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PA0 PA1 PA2 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */


/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
