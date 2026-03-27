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
// Allocate the draw buffer (1/10th of screen size * 2 bytes per pixel)
static uint8_t draw_buf[LCD_W * (LCD_H / 10) * 2];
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
  .priority = (osPriority_t) osPriorityHigh,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
osStatus_t osThreadDetach(osThreadId_t thread_id);
void my_disp_flush(lv_display_t * disp, const lv_area_t * area, uint8_t * px_map);
/* USER CODE END FunctionPrototypes */

void Start_Blinking_Led(void *argument);
void Start_GUI_Task(void *argument);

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

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of Blinking_Led */
  Blinking_LedHandle = osThreadNew(Start_Blinking_Led, NULL, &Blinking_Led_attributes);

  /* creation of GUI_LCD */
  GUI_LCDHandle = osThreadNew(Start_GUI_Task, NULL, &GUI_LCD_attributes);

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

/* USER CODE BEGIN Header_Start_GUI_Task */
/**
* @brief Function implementing the GUI_LCD thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Start_GUI_Task */
void Start_GUI_Task(void *argument)
{
  /* USER CODE BEGIN Start_GUI_Task */
  // 1. Initialize LVGL core & timekeeping
  lv_init();
  lv_tick_set_cb(HAL_GetTick);

  // 2. Initialize your physical LCD hardware
  lcd_init(); 

  // 3. Create the LVGL display object
  lv_display_t * disp = lv_display_create(LCD_W, LCD_H);

  // 4. Assign the buffer to the display
  lv_display_set_buffers(disp, draw_buf, NULL, sizeof(draw_buf), LV_DISPLAY_RENDER_MODE_PARTIAL);

  // 5. Assign your flush callback
  lv_display_set_flush_cb(disp, my_disp_flush);

  // ---------------------------------------------------------
  // Optional: Draw a test screen to verify it works!
  // ---------------------------------------------------------
  lv_obj_t * screen = lv_screen_active();
  lv_obj_set_style_bg_color(screen, lv_color_hex(0x003366), LV_PART_MAIN); // Dark blue background

  lv_obj_t * label = lv_label_create(screen);
  lv_label_set_text(label, "LVGL on FSMC!");
  lv_obj_set_style_text_color(label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
  lv_obj_center(label);

  /* Infinite loop */
  for(;;)
  {
    lv_timer_handler(); // Let LVGL process UI updates
    osDelay(5);         // Yield 5ms to other tasks
  }
  /* USER CODE END Start_GUI_Task */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
osStatus_t osThreadDetach(osThreadId_t thread_id)
{
    (void)thread_id;
    return osOK;
}

// The LVGL display flush callback
void my_disp_flush(lv_display_t * disp, const lv_area_t * area, uint8_t * px_map)
{
    // Cast the 8-bit map to a 16-bit map since your color depth is 16
    uint16_t * color_p = (uint16_t *)px_map;

    // 1. Set the drawing region using your existing function
    lcd_set_address(area->x1, area->y1, area->x2, area->y2);

    // 2. Calculate the number of pixels to transfer
    uint32_t width = lv_area_get_width(area);
    uint32_t height = lv_area_get_height(area);
    uint32_t total_pixels = width * height;

    // 3. Blast the pixels to the FSMC RAM
    // Since FSMC is mapped directly to memory, we can write directly to the LCD_RAM register
    for(uint32_t i = 0; i < total_pixels; i++) {
        LCD->LCD_RAM = color_p[i]; 
    }

    // 4. IMPORTANT: Tell LVGL the transfer is complete
    lv_display_flush_ready(disp);
}
/* USER CODE END Application */

