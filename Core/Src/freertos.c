/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lvgl.h"
#include "lcd.h"
#include "touch.h"
#include "sensor.h"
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
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for Blinking_Led */
osThreadId_t Blinking_LedHandle;
const osThreadAttr_t Blinking_Led_attributes = {
  .name = "Blinking_Led",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for GUI_LCD */
osThreadId_t GUI_LCDHandle;
const osThreadAttr_t GUI_LCD_attributes = {
  .name = "GUI_LCD",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Read_Sensor */
osThreadId_t Read_SensorHandle;
const osThreadAttr_t Read_Sensor_attributes = {
  .name = "Read_Sensor",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for Potentiometer */
osMessageQueueId_t PotentiometerHandle;
const osMessageQueueAttr_t Potentiometer_attributes = {
  .name = "Potentiometer"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
// User-side compatibility stub for LVGL
osStatus_t osThreadDetach(osThreadId_t thread_id);

/* USER CODE END FunctionPrototypes */

void Start_Blinking_Led(void *argument);
extern void Start_GUI_Task(void *argument);
void Start_Read_Sensor(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of Potentiometer */
  PotentiometerHandle = osMessageQueueNew (1, sizeof(uint16_t), &Potentiometer_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of Blinking_Led */
  Blinking_LedHandle = osThreadNew(Start_Blinking_Led, NULL, &Blinking_Led_attributes);

  /* creation of GUI_LCD */
  GUI_LCDHandle = osThreadNew(Start_GUI_Task, NULL, &GUI_LCD_attributes);

  /* creation of Read_Sensor */
  Read_SensorHandle = osThreadNew(Start_Read_Sensor, NULL, &Read_Sensor_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_Start_Blinking_Led */
/**
  * @brief  Function implementing the Blinking_Led thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_Start_Blinking_Led */
void Start_Blinking_Led(void *argument)
{
  /* USER CODE BEGIN Start_Blinking_Led */
  /* Infinite loop */
  for(;;)
  {
    HAL_GPIO_TogglePin(LED_DEBUG_GPIO_Port, LED_DEBUG_Pin);
    osDelay(1000);
  }
  /* USER CODE END Start_Blinking_Led */
}

/* USER CODE BEGIN Header_Start_Read_Sensor */
/**
* @brief Function implementing the Read_Sensor thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Start_Read_Sensor */
void Start_Read_Sensor(void *argument)
{
  /* USER CODE BEGIN Start_Read_Sensor */
  uint16_t potentiometer_value;

  sensor_init();
  /* Infinite loop */
  for(;;)
  {
    sensor_read();

    potentiometer_value = sensor_get_potentiometer();
    (void)osMessageQueuePut(PotentiometerHandle, &potentiometer_value, 0U, 0U);

    osDelay(500);
  }
  /* USER CODE END Start_Read_Sensor */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
osStatus_t osThreadDetach(osThreadId_t thread_id)
{
    (void)thread_id;
    return osOK;
}
/* USER CODE END Application */

