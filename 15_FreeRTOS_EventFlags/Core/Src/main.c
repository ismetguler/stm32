/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define FLAG_KAPI     (1 << 0) // 0. Bit (Binary: 0001) -> Decimal 1
#define FLAG_PENCERE  (1 << 1) // 1. Bit (Binary: 0010) -> Decimal 2
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* Definitions for KontrolTask */
osThreadId_t KontrolTaskHandle;
const osThreadAttr_t KontrolTask_attributes = {
  .name = "KontrolTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for KapiTask */
osThreadId_t KapiTaskHandle;
const osThreadAttr_t KapiTask_attributes = {
  .name = "KapiTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal,
};
/* Definitions for PencereTask */
osThreadId_t PencereTaskHandle;
const osThreadAttr_t PencereTask_attributes = {
  .name = "PencereTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for myEvent01 */
osEventFlagsId_t myEvent01Handle;
const osEventFlagsAttr_t myEvent01_attributes = {
  .name = "myEvent01"
};
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
void StartKontrolTask(void *argument);
void StartKapiTask(void *argument);
void StartPencereTask(void *argument);

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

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
  /* creation of KontrolTask */
  KontrolTaskHandle = osThreadNew(StartKontrolTask, NULL, &KontrolTask_attributes);

  /* creation of KapiTask */
  KapiTaskHandle = osThreadNew(StartKapiTask, NULL, &KapiTask_attributes);

  /* creation of PencereTask */
  PencereTaskHandle = osThreadNew(StartPencereTask, NULL, &PencereTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* Create the event(s) */
  /* creation of myEvent01 */
  myEvent01Handle = osEventFlagsNew(&myEvent01_attributes);

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOH_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartKontrolTask */
/**
  * @brief  Function implementing the KontrolTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartKontrolTask */
void StartKontrolTask(void *argument)
{
  /* USER CODE BEGIN 5 */
	uint32_t flags;
  /* Infinite loop */
  for(;;)
  {
	  // 1. Handle
	      // 2. Beklenen Bayraklar: (FLAG_KAPI | FLAG_PENCERE) -> İkisini de istiyorum!
	      // 3. Seçenekler:
	      //    osFlagsWaitAll: HEPSİ gelmeden uyanmam! (AND Mantığı)
	      //    osFlagsNoClear: Bayrakları silme (Kalıcı olsun)
	      // 4. Bekleme Süresi: Sonsuz

	      flags = osEventFlagsWait(myEvent01Handle, FLAG_KAPI | FLAG_PENCERE, osFlagsWaitAll, osWaitForever);

	      // Eğer buraya geldiysek, EMİNİZ ki hem Kapı hem Pencere bayrağı kalkmıştır.
	      if (flags > 0) // Hata kontrolü (Basitçe)
	      {
	         // SİSTEM HAZIR! LED'i Yak.
	         HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, GPIO_PIN_SET);
	      }
  }
  /* USER CODE END 5 */
}

/* USER CODE BEGIN Header_StartKapiTask */
/**
* @brief Function implementing the KapiTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartKapiTask */
void StartKapiTask(void *argument)
{
  /* USER CODE BEGIN StartKapiTask */
  /* Infinite loop */
  for(;;)
  {
	  // Kapı kapanıyor gibi bekle...
	  	      osDelay(2000);
	  	      // osEventFlagsSet: Belirtilen bayrağı '1' yapar.
	  	          osEventFlagsSet(myEvent01Handle, FLAG_KAPI);
	  	          // Bir daha işlem yapmasın diye uzun uyku (veya taskı silebilirsin)
	  	              osDelay(osWaitForever);
  }
  /* USER CODE END StartKapiTask */
}

/* USER CODE BEGIN Header_StartPencereTask */
/**
* @brief Function implementing the PencereTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartPencereTask */
void StartPencereTask(void *argument)
{
  /* USER CODE BEGIN StartPencereTask */
  /* Infinite loop */
  for(;;)
  {
	  // Pencere biraz geç kapanıyor...
	      osDelay(4000);
	      // 1. BİTİ (FLAG_PENCERE) KALDIR!
	          osEventFlagsSet(myEvent01Handle, FLAG_PENCERE);

	          osDelay(osWaitForever);
  }
  /* USER CODE END StartPencereTask */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM1 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM1)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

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
