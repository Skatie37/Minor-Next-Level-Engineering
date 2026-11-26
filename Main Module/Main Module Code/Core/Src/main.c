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

//#include <SS_display.h>
#include <button.h>
#include <pwm.h>
#include <app_led.h>
#include <app_ss_display.h>
#include <timer.h>
#include <main_module.h>
#include <i2c_master.h>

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
ADC_HandleTypeDef hadc;

I2C_HandleTypeDef hi2c1;

SPI_HandleTypeDef hspi1;
SPI_HandleTypeDef hspi2;
DMA_HandleTypeDef hdma_spi1_tx;

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim15;

/* USER CODE BEGIN PV */


BTN_HandleTypeDef hbtn1;
BTN_HandleTypeDef hbtn2;
BTN_HandleTypeDef hbtn3;
BTN_HandleTypeDef hbtn4;

extern  BTN_HandleTypeDef* pbuttonhandler[MAX_BUTTONS];
extern uint8_t button_count;


extern Data_Structure_MainModule_TypeDef main_module_data;
extern uint8_t RxTxBuffer[MAX_QUEUE_SIZE][MAX_BUFFER_SIZE];
extern uint8_t RxTxBufferHeader[MAX_QUEUE_SIZE][HEADER_FRAME_SIZE];
extern Game_Data_TypeDef game_data;
extern uint8_t QueCounter;

Game_Data_TypeDef *pgame_data = &game_data;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_ADC_Init(void);
static void MX_I2C1_Init(void);
static void MX_SPI1_Init(void);
static void MX_SPI2_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM15_Init(void);
static void MX_TIM3_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{


	/********************************************
	 * BUTTON CALLBACK
	 ********************************************/
    // Check what button the interrupt came from
	for(uint8_t i = 0; i < 4; i++)
	{
		BTN_HandleTypeDef *btn = pbuttonhandler[i];

		if (btn->GPIO_Pin == GPIO_Pin)
		{
			GPIO_PinState btn_state = HAL_GPIO_ReadPin(btn->GPIO_Port, btn->GPIO_Pin);
			uint32_t current_tick = HAL_GetTick();

			//button is pressed (active high (only button 1))
			if(btn->GPIO_Pin == Button_1_Pin && btn_state == GPIO_PIN_SET)
			{
				btn->event = BTN_EVT_SET;
				btn->dbs_last_tick = current_tick;
			}
			//button is pressed (active low) (except button 1))
			else if(btn->GPIO_Pin != Button_1_Pin && btn_state == GPIO_PIN_RESET)
			{
				btn->event = BTN_EVT_SET;
				btn->dbs_last_tick = current_tick;
			}
			//button is released
			else
			{
				btn->event = BTN_EVT_RESET;
				btn->dbr_last_tick = current_tick;
				btn->timeout_last_tick = current_tick;
			}


			break;
		}
	}

	uint8_t *pBufferHeader = (uint8_t*)&RxTxBufferHeader[QueCounter];

	/********************************************
	* GAME MODULE 1 INTERRUPT CALLBACK
	********************************************/
	if(EXTI_INT5_Pin ==  GPIO_Pin)
	{
		//TODO SLAVE INT COUNTER IS NOT USED? MAKE A FUNCTION TO HANDLE INTERRUPTS
		/*
		 * make a struct with data about the interrupt.
		 * - what pin send an interrupt
		 * - interrupt counter
		 */
		game_data.slave_int_counter++;
		HAL_I2C_Master_Receive_IT(&hi2c1, (GAME_MODULE_5_DEV_ADDR<<1), &pBufferHeader[HEADER_FRAME_REG], HEADER_FRAME_SIZE);
	}
	if(EXTI_INT4_Pin ==  GPIO_Pin)
	{
		game_data.slave_int_counter++;
		HAL_I2C_Master_Receive_IT(&hi2c1, (GAME_MODULE_4_DEV_ADDR<<1), &pBufferHeader[HEADER_FRAME_REG], HEADER_FRAME_SIZE);
	}
	if(EXTI_INT3_Pin ==  GPIO_Pin)
	{
		game_data.slave_int_counter++;
		HAL_I2C_Master_Receive_IT(&hi2c1, (GAME_MODULE_3_DEV_ADDR<<1), &pBufferHeader[HEADER_FRAME_REG], HEADER_FRAME_SIZE);
	}
	if(EXTI_INT2_Pin ==  GPIO_Pin)
	{
		game_data.slave_int_counter++;
		HAL_I2C_Master_Receive_IT(&hi2c1, (GAME_MODULE_2_DEV_ADDR<<1), &pBufferHeader[HEADER_FRAME_REG], HEADER_FRAME_SIZE);
	}
	if(EXTI_INT1_Pin ==  GPIO_Pin)
	{
		game_data.slave_int_counter++;
		HAL_I2C_Master_Receive_IT(&hi2c1, (GAME_MODULE_1_DEV_ADDR<<1), &pBufferHeader[HEADER_FRAME_REG], HEADER_FRAME_SIZE);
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
  MX_DMA_Init();
  MX_ADC_Init();
  MX_I2C1_Init();
  MX_SPI1_Init();
  MX_SPI2_Init();
  MX_TIM1_Init();
  MX_TIM15_Init();
  MX_TIM3_Init();
  /* USER CODE BEGIN 2 */

  button_init(&hbtn1, Button_1_GPIO_Port, Button_1_Pin);
  button_init(&hbtn2, Button_2_GPIO_Port, Button_2_Pin);
  button_init(&hbtn3, Button_3_GPIO_Port, Button_3_Pin);
  button_init(&hbtn4, Button_4_GPIO_Port, Button_4_Pin);

  pwm_init(&htim1);
  timer_init();
  i2c_init();
  app_mm_init();


  app_rgb_led_init();

  app_set_ext_rgb_led_color(LED_YELLOW);


  HAL_Delay(500);

  HAL_GPIO_WritePin(Device_Power_EN_GPIO_Port, Device_Power_EN_Pin, SET);

  HAL_GPIO_WritePin(EN_5V_1_GPIO_Port, EN_5V_1_Pin, SET);


  HAL_TIM_Base_Start_IT(&htim3);

  app_ss_display_set_numbers(0,0);

  //test variables
  uint8_t SS_first_digit = 0;
  uint8_t toggle = 0;

  uint8_t toggle1 = 0;

  uint8_t toggle2 = 0;

  uint8_t toggle3 = 0;

  uint8_t toggle4 = 0;

  main_module_data.CONN_MOD_LSB = 0b0000000;

  HAL_GPIO_WritePin(User_LED_2_GPIO_Port, User_LED_2_Pin, SET);
//  main_module_data.CONN_MOD_MSB = 0xFF;


  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  timer_do();
	  button_do();
	  mm_process_comm_do();
	  app_ss_display_update_ss_timer_do();

	  app_update_data_do();

	  app_gameloop_do();



	  BTN_State_t btn1_state = button_get_state(&hbtn1);
	  BTN_State_t btn2_state = button_get_state(&hbtn2);
	  BTN_State_t btn3_state = button_get_state(&hbtn3);
	  BTN_State_t btn4_state = button_get_state(&hbtn4);

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */


	  if(main_module_data.DUMMY_ADDR_1 != 0x11)
	  {
		  HAL_GPIO_TogglePin(User_LED_2_GPIO_Port, User_LED_2_Pin);
		  main_module_data.DUMMY_ADDR_1 = 0x11;
	  }
	  if(main_module_data.DUMMY_ADDR_3 != 0x33)
	  {
		  HAL_GPIO_TogglePin(User_LED_2_GPIO_Port, User_LED_2_Pin);
		  main_module_data.DUMMY_ADDR_3 = 0x33;
	  }
	  if(main_module_data.DUMMY_ADDR_4 != 0x44)
	  {
		  HAL_GPIO_TogglePin(User_LED_2_GPIO_Port, User_LED_2_Pin);
		  main_module_data.DUMMY_ADDR_4 = 0x44;
	  }
	  if(main_module_data.DUMMY_ADDR_6 != 0x66)
	  {
		  HAL_GPIO_TogglePin(User_LED_2_GPIO_Port, User_LED_2_Pin);
		  main_module_data.DUMMY_ADDR_6 = 0x66;
	  }


	  if(btn1_state == BTN_SHORT_PRESS)
	  {
//		  app_ss_display_set_numbers(1,0);
		  if(toggle1 == 0)
			  app_ss_display_show();
		  else
			  app_ss_display_hide();

		  toggle1 ^= 1;
	  }
	  if(btn2_state == BTN_SHORT_PRESS)
	  {
//		  app_ss_display_set_numbers(2,0);
		  if(toggle == 0)
		  {
			  app_ss_display_start_timer();
			  toggle = 1;
		  }
		  else if(toggle == 1)
		  {
			  app_ss_display_stop_timer();
			  toggle = 0;
		  }


//		  app_ss_display_set_numbers(2,0);
	  }
	  if(btn3_state == BTN_SHORT_PRESS)
	  {
		  if(toggle3 == 0)
			  app_ss_display_set_start_time(5, 5);
		  else
			  app_ss_display_reset_start_time();

		  toggle3 ^= 1;

//		  app_mm_scan_modules();
	  }
	  if(btn4_state == BTN_SHORT_PRESS)
	  {

		  switch(SS_first_digit)
		  {
		  case 0:
			  app_mm_scan_modules();
//			  app_ss_display_set_numbers(1000,0);
			  SS_first_digit = 1;
			  break;
		  case 1:
//			  app_ss_display_set_numbers(2000,0);
			  uint16_t mask;
			  mask = app_get_conn_modules_mask();
			  SS_first_digit = 0;
			  break;
//		  case 2:
//			  app_ss_display_set_numbers(3000,0);
//			  SS_first_digit = 3;
//			  break;
//		  case 3:
//			  app_ss_display_set_numbers(4000,0);
//			  SS_first_digit = 4;
//			  break;
//		  case 4:
//			  app_ss_display_set_numbers(5000,0);
//			  SS_first_digit = 5;
//			  break;
//		  case 5:
//			  app_ss_display_set_numbers(0000,0);
//			  SS_first_digit = 0;
//			  break;
		  }
	  }

	  if(btn1_state == BTN_LONG_PRESS)
	  {
		  HAL_GPIO_WritePin(User_LED_1_GPIO_Port, User_LED_1_Pin, SET);
		  HAL_GPIO_WritePin(Device_Power_EN_GPIO_Port, Device_Power_EN_Pin, RESET);
	  }
	  if(btn2_state == BTN_LONG_PRESS)
	  {
		  app_ss_display_stop_timer();
//		  app_ss_display_set_numbers(20,0);
	  }
	  if(btn3_state == BTN_LONG_PRESS)
	  {
		  app_ss_display_set_numbers(30,0);
	  }
	  if(btn4_state == BTN_LONG_PRESS)
	  {
//		  pgame_data->game_state = GAME_IDLE;

		  app_set_mm_game_status(GAME_IDLE);
		  app_ss_display_show();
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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_HSI14;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSI14State = RCC_HSI14_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.HSI14CalibrationValue = 16;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL12;
  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_I2C1;
  PeriphClkInit.I2c1ClockSelection = RCC_I2C1CLKSOURCE_HSI;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC_Init(void)
{

  /* USER CODE BEGIN ADC_Init 0 */

  /* USER CODE END ADC_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC_Init 1 */

  /* USER CODE END ADC_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc.Instance = ADC1;
  hadc.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
  hadc.Init.Resolution = ADC_RESOLUTION_12B;
  hadc.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc.Init.ScanConvMode = ADC_SCAN_DIRECTION_FORWARD;
  hadc.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc.Init.LowPowerAutoWait = DISABLE;
  hadc.Init.LowPowerAutoPowerOff = DISABLE;
  hadc.Init.ContinuousConvMode = DISABLE;
  hadc.Init.DiscontinuousConvMode = DISABLE;
  hadc.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc.Init.DMAContinuousRequests = DISABLE;
  hadc.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  if (HAL_ADC_Init(&hadc) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel to be converted.
  */
  sConfig.Channel = ADC_CHANNEL_3;
  sConfig.Rank = ADC_RANK_CHANNEL_NUMBER;
  sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
  if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC_Init 2 */

  /* USER CODE END ADC_Init 2 */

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
  hi2c1.Init.Timing = 0x00201D2B;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 7;
  hspi1.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi1.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief SPI2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI2_Init(void)
{

  /* USER CODE BEGIN SPI2_Init 0 */

  /* USER CODE END SPI2_Init 0 */

  /* USER CODE BEGIN SPI2_Init 1 */

  /* USER CODE END SPI2_Init 1 */
  /* SPI2 parameter configuration*/
  hspi2.Instance = SPI2;
  hspi2.Init.Mode = SPI_MODE_MASTER;
  hspi2.Init.Direction = SPI_DIRECTION_2LINES;
  hspi2.Init.DataSize = SPI_DATASIZE_4BIT;
  hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi2.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi2.Init.NSS = SPI_NSS_SOFT;
  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
  hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi2.Init.CRCPolynomial = 7;
  hspi2.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi2.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
  if (HAL_SPI_Init(&hspi2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI2_Init 2 */

  /* USER CODE END SPI2_Init 2 */

}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 1600-1;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 1000-1;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_4) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */
  HAL_TIM_MspPostInit(&htim1);

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 250-1;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 250-1;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief TIM15 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM15_Init(void)
{

  /* USER CODE BEGIN TIM15_Init 0 */

  /* USER CODE END TIM15_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM15_Init 1 */

  /* USER CODE END TIM15_Init 1 */
  htim15.Instance = TIM15;
  htim15.Init.Prescaler = 0;
  htim15.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim15.Init.Period = 65535;
  htim15.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim15.Init.RepetitionCounter = 0;
  htim15.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim15) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim15, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim15) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim15, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim15, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim15, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM15_Init 2 */

  /* USER CODE END TIM15_Init 2 */
  HAL_TIM_MspPostInit(&htim15);

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Channel2_3_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel2_3_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel2_3_IRQn);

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
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOF, EN_5V_1_Pin|Batt_Voltage_ADC_EN_Pin|LCD_RESET_Pin|Device_Power_EN_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, EN_3V3_2_Pin|EN_5V_2_Pin|SS_RCLK_Pin|SS__OE_Pin
                          |SD_CS_Pin|EN_5V_3_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, SS_CA1_Pin|SS_CA2_Pin|SS_CA3_Pin|SS_CA4_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, EN_5V_4_Pin|EN_3V3_4_Pin|LCD__DC_Pin|LCD__CS_Pin
                          |User_LED_1_Pin|User_LED_2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : Button_3_Pin Button_2_Pin Button_4_Pin */
  GPIO_InitStruct.Pin = Button_3_Pin|Button_2_Pin|Button_4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : EN_5V_1_Pin Batt_Voltage_ADC_EN_Pin LCD_RESET_Pin Device_Power_EN_Pin */
  GPIO_InitStruct.Pin = EN_5V_1_Pin|Batt_Voltage_ADC_EN_Pin|LCD_RESET_Pin|Device_Power_EN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

  /*Configure GPIO pins : EXTI_INT1_Pin EXTI_INT2_Pin EXTI_INT3_Pin EXTI_INT4_Pin
                           EXTI_INT5_Pin EXTI_INT11_Pin EXTI_INT10_Pin EXTI_INT9_Pin
                           EXTI_INT8_Pin EXTI_INT7_Pin EN_3V3_3_Pin EXTI_INT6_Pin */
  GPIO_InitStruct.Pin = EXTI_INT1_Pin|EXTI_INT2_Pin|EXTI_INT3_Pin|EXTI_INT4_Pin
                          |EXTI_INT5_Pin|EXTI_INT11_Pin|EXTI_INT10_Pin|EXTI_INT9_Pin
                          |EXTI_INT8_Pin|EXTI_INT7_Pin|EN_3V3_3_Pin|EXTI_INT6_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : EN_3V3_2_Pin EN_5V_2_Pin SS_RCLK_Pin SS__OE_Pin
                           SD_CS_Pin EN_5V_3_Pin */
  GPIO_InitStruct.Pin = EN_3V3_2_Pin|EN_5V_2_Pin|SS_RCLK_Pin|SS__OE_Pin
                          |SD_CS_Pin|EN_5V_3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : SS_CA1_Pin SS_CA2_Pin SS_CA3_Pin SS_CA4_Pin
                           EN_5V_4_Pin EN_3V3_4_Pin LCD__DC_Pin LCD__CS_Pin
                           User_LED_1_Pin User_LED_2_Pin */
  GPIO_InitStruct.Pin = SS_CA1_Pin|SS_CA2_Pin|SS_CA3_Pin|SS_CA4_Pin
                          |EN_5V_4_Pin|EN_3V3_4_Pin|LCD__DC_Pin|LCD__CS_Pin
                          |User_LED_1_Pin|User_LED_2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : Button_1_Pin */
  GPIO_InitStruct.Pin = Button_1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(Button_1_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI0_1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI0_1_IRQn);

  HAL_NVIC_SetPriority(EXTI2_3_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI2_3_IRQn);

  HAL_NVIC_SetPriority(EXTI4_15_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI4_15_IRQn);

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

#ifdef  USE_FULL_ASSERT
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
