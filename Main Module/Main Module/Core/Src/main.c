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
#include <general_settings.h>
#include <main_module.h>
#include <pwm.h>
#include <addr_led.h>
#include <led.h>
#include <timer.h>
#include <button.h>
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
I2C_HandleTypeDef hi2c1;

SPI_HandleTypeDef hspi1;

TIM_HandleTypeDef htim1;

/* USER CODE BEGIN PV */
LED_HandleTypeDef hled1;
LED_HandleTypeDef hled2;
LED_HandleTypeDef hled3;

RGB_HandleTypeDef hrgb1;

BTN_HandleTypeDef hbtn1;



extern  BTN_HandleTypeDef* pbuttonhandler[MAX_BUTTONS];
extern uint8_t button_count;

extern Data_Structure_MainModule_TypeDef main_module_data;
extern uint8_t RxTxBuffer[MAX_QUEUE_SIZE][MAX_BUFFER_SIZE];
extern uint8_t RxTxBufferHeader[MAX_QUEUE_SIZE][HEADER_FRAME_SIZE];
extern Game_Data_TypeDef game_data;

extern uint8_t QueCounter;

uint8_t *pGameData = (uint8_t *)&main_module_data;


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void PeriphCommonClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM1_Init(void);
static void MX_SPI1_Init(void);
static void MX_I2C1_Init(void);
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
	for(uint8_t i = 0; i < button_count; i++)
	{
		BTN_HandleTypeDef *btn = pbuttonhandler[i];

		if (btn->GPIO_Pin == GPIO_Pin)
		{
			GPIO_PinState btn_state = HAL_GPIO_ReadPin(btn->GPIO_Port, btn->GPIO_Pin);
			uint32_t current_tick = HAL_GetTick();

			//button is pressed (active low)
			if(btn_state == GPIO_PIN_RESET)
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
	if(MODULE_1_INT_PIN ==  GPIO_Pin)
	{
		//counter that counts howmany interrupts have been triggered
		game_data.slave_int_counter++;
		HAL_I2C_Master_Receive_IT(&hi2c1, (GAME_MODULE_4_DEV_ADDR<<1), &pBufferHeader[HEADER_FRAME_REG], HEADER_FRAME_SIZE);
	}
	/********************************************
	* GAME MODULE 2 INTERRUPT CALLBACK
	********************************************/
	if(MODULE_2_INT_PIN ==  GPIO_Pin)
	{
		//counter that counts howmany interrupts have been triggered
		game_data.slave_int_counter++;
		HAL_I2C_Master_Receive_IT(&hi2c1, (GAME_MODULE_3_DEV_ADDR<<1), &pBufferHeader[HEADER_FRAME_REG], HEADER_FRAME_SIZE);
	}
	/********************************************
	* GAME MODULE 3 INTERRUPT CALLBACK
	********************************************/
	if(MODULE_3_INT_PIN ==  GPIO_Pin)
	{
		//counter that counts howmany interrupts have been triggered
		game_data.slave_int_counter++;
		HAL_I2C_Master_Receive_IT(&hi2c1, (GAME_MODULE_2_DEV_ADDR<<1), &pBufferHeader[HEADER_FRAME_REG], HEADER_FRAME_SIZE);
	}

}


uint8_t counter = 0;
bool err_code = false;

bool test(void)
{



	switch(counter)
	{
	case 1:
		i2c_read_IT(GAME_MODULE_3_DEV_ADDR, MM_DUMMY_ADDR_4_REG, MM_DUMMY_ADDR_6_REG, 1);

		break;
	case 2:
		//device address
		if(RxTxBufferHeader[0][HF_DEV_ADDR_REG] != GAME_MODULE_3_DEV_ADDR)
			err_code = true;
		//RW BIT
		if((RxTxBufferHeader[0][RW_INFO_REG] & MSTR_DATA_MASK) != MSTR_DATA)
			err_code = true;

		if((RxTxBufferHeader[0][RW_INFO_REG] & RW_MASK) != RW_SET_READ)
			err_code = true;
		//the address we are reading from
		if(RxTxBufferHeader[0][RW_ADDR_REG] != MM_DUMMY_ADDR_4_REG)
			err_code = true;

		if(RxTxBufferHeader[0][W_TO_R_FROM_ADDR_REG] != MM_DUMMY_ADDR_6_REG)
			err_code = true;

		if(RxTxBufferHeader[0][DATA_SIZE_LSB_REG] != 0x01)
			err_code = true;

		if(RxTxBufferHeader[0][DATA_SIZE_MSB_REG] != 0x00)
			err_code = true;

		if(main_module_data.DUMMY_ADDR_6 != 0x44)
			err_code = true;

		if(RxTxBuffer[0][0] != 0x44)
			err_code = true;

		i2c_write_IT(GAME_MODULE_3_DEV_ADDR, MM_DUMMY_ADDR_3_REG, MM_DUMMY_ADDR_1_REG, 1);

		break;
	case 3:
		//device address
		if(RxTxBufferHeader[1][HF_DEV_ADDR_REG] != GAME_MODULE_3_DEV_ADDR)
			err_code = true;
		//RW BIT
		if((RxTxBufferHeader[1][RW_INFO_REG] & MSTR_DATA_MASK) != MSTR_DATA)
			err_code = true;

		if((RxTxBufferHeader[1][RW_INFO_REG] & RW_MASK) != RW_SET_WRITE)
			err_code = true;
		//the address we are reading from
		if(RxTxBufferHeader[1][RW_ADDR_REG] != MM_DUMMY_ADDR_3_REG)
			err_code = true;

		if(RxTxBufferHeader[1][W_TO_R_FROM_ADDR_REG] != MM_DUMMY_ADDR_1_REG)
			err_code = true;

		if(RxTxBufferHeader[1][DATA_SIZE_LSB_REG] != 0x01)
			err_code = true;

		if(RxTxBufferHeader[1][DATA_SIZE_MSB_REG] != 0x00)
			err_code = true;

		if(RxTxBuffer[1][0] != 0x11)
			err_code = true;

		i2c_read_IT(GAME_MODULE_3_DEV_ADDR, MM_DUMMY_ADDR_3_REG, MM_DUMMY_ADDR_6_REG, 1);

		break;
	case 4:
		//device address
		if(RxTxBufferHeader[2][HF_DEV_ADDR_REG] != GAME_MODULE_3_DEV_ADDR)
			err_code = true;

		if((RxTxBufferHeader[2][RW_INFO_REG] & RW_MASK) != RW_SET_READ)
			err_code = true;
		//RW BIT
		if((RxTxBufferHeader[2][RW_INFO_REG] & MSTR_DATA_MASK) != MSTR_DATA)
			err_code = true;
		//the address we are reading from
		if(RxTxBufferHeader[2][RW_ADDR_REG] != MM_DUMMY_ADDR_3_REG)
			err_code = true;

		if(RxTxBufferHeader[2][W_TO_R_FROM_ADDR_REG] != MM_DUMMY_ADDR_6_REG)
			err_code = true;

		if(RxTxBufferHeader[2][DATA_SIZE_LSB_REG] != 0x01)
			err_code = true;

		if(RxTxBufferHeader[2][DATA_SIZE_MSB_REG] != 0x00)
			err_code = true;

		if(main_module_data.DUMMY_ADDR_6 != 0x11)
			err_code = true;

		if(RxTxBuffer[2][0] != 0x11)
			err_code = true;
		break;
	case 5:

		break;
	case 6:

		break;
	case 7:

		break;
	case 8:

		break;
	case 9:
		if(err_code != true)
			HAL_GPIO_WritePin(USER_LED_GPIO_Port, USER_LED_Pin, SET);
		break;

	default:
	}

	return SUCCESS;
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

  /* Configure the peripherals common clocks */
  PeriphCommonClock_Config();

  /* USER CODE BEGIN SysInit */
HAL_Delay(1000);
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM1_Init();
  MX_SPI1_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */

  /*******************************************************************
   * 	INITIALIZATION OF DRIVERS
   *******************************************************************/
  pwm_init(&htim1);
  timer_init();
  addr_led_init();
  i2c_init();
  button_init(&hbtn1, BUTTON_GPIO_Port, BUTTON_Pin);
  led_rgb_init(&hrgb1, &htim1, TIM_CHANNEL_3, TIM_CHANNEL_1, TIM_CHANNEL_2);


  app_mm_init();

  HAL_GPIO_WritePin(USER_LED_GPIO_Port, USER_LED_Pin, RESET);

//  led_init(&hled1, &htim1, TIM_CHANNEL_3);		//R
//  led_init(&hled2, &htim1, TIM_CHANNEL_1);		//G
//  led_init(&hled3, &htim1, TIM_CHANNEL_2);		//B

//  led_rgb_set(&hrgb1, LED_MODE_PULSE, YELLOW, 100, 500);
//  led_set(&hled1, LED_MODE_IDLE, 0, 0);		//RED
//  led_set(&hled2, LED_MODE_IDLE, 0, 0);		//GREEN
//  led_set(&hled3, LED_MODE_IDLE, 0, 0);		//BLUE
//  addr_led_set_color(3, RED, 50);
//  addr_led_set_color(2, BLUE, 100);

  GAME_State_t gamestate = GAME_START_UP;

  //test
  main_module_data.CONN_MOD_LSB = 0b00000100;



  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  timer_do();
	  addr_led_do();
	  led_rgb_do(&hrgb1);
	  button_do();
	  mm_process_comm_do();


//	  if(timer_is_flag(T100MS))
//	  {
//		  counter++;
//		  test();
//	  }




//	  if(main_module_data.DUMMY_ADDR_5 == 0x44)
//	  {
//		  HAL_GPIO_WritePin(USER_LED_GPIO_Port,USER_LED_Pin, SET);
//		  HAL_Delay(1000);
//		  HAL_GPIO_WritePin(USER_LED_GPIO_Port,USER_LED_Pin, RESET);
//		  main_module_data.DUMMY_ADDR_5 = 0x55;
//	  }


	  BTN_State_t btn1_state = button_get_state(&hbtn1);

	/*******************************************************************
	 * 	STATE MACHINE FOR THE GAME
	 *******************************************************************/

	  switch(gamestate)
	  {
	/*******************************************************************
	* 	GAME_START_UP
	*******************************************************************/
	  case GAME_START_UP:
		  //SHORT BUTTON PRESS
		  if(btn1_state == BTN_SHORT_PRESS)
		  {
			  gamestate = GAME_IDLE;
			  app_set_game_status(GAME_START);
		  }
		  //LONG BUTTON PRESS
		  else if(btn1_state == BTN_LONG_PRESS)
		  {
			  gamestate = GAME_IDLE;
		  }

		  break;
	/*******************************************************************
	* 	GAME_IDLE
	*******************************************************************/
	  case GAME_IDLE:
		  //SHORT BUTTON PRESS
		  if(btn1_state == BTN_SHORT_PRESS)
		  {
			  i2c_read_IT(GAME_MODULE_3_DEV_ADDR, MM_DUMMY_ADDR_3_REG, MM_DUMMY_ADDR_6_REG, 1);
//			  i2c_write_IT(GAME_MODULE_3_DEV_ADDR, DUMMY_ADDR_5_REG, DUMMY_ADDR_3_REG, 1);

		  }
		  //LONG BUTTON PRESS
		  else if(btn1_state == BTN_LONG_PRESS)
		  {
			  i2c_read_IT(GAME_MODULE_3_DEV_ADDR, MM_DUMMY_ADDR_4_REG, MM_DUMMY_ADDR_6_REG, 1);
//			  i2c_write_IT(GAME_MODULE_3_DEV_ADDR, DUMMY_ADDR_5_REG, DUMMY_ADDR_4_REG, 1);

		  }

		  break;

	/*******************************************************************
	* 	GAME_INIT
	*******************************************************************/
	  case GAME_INIT:
		  //SHORT BUTTON PRESS
		  if(btn1_state == BTN_SHORT_PRESS)
		  {

		  }
		  //LONG BUTTON PRESS
		  else if(btn1_state == BTN_LONG_PRESS)
		  {

		  }

		  break;

	/*******************************************************************
	* 	GAME_LOOP
	*******************************************************************/
	  case GAME_LOOP:
		  //SHORT BUTTON PRESS
		  if(btn1_state == BTN_SHORT_PRESS)
		  {

		  }
		  //LONG BUTTON PRESS
		  else if(btn1_state == BTN_LONG_PRESS)
		  {

		  }

		  break;

	/*******************************************************************
	* 	SAME_SCORESCREEN
	*******************************************************************/
	  case GAME_SCORESCREEN:
		  //SHORT BUTTON PRESS
		  if(btn1_state == BTN_SHORT_PRESS)
		  {

		  }
		  //LONG BUTTON PRESS
		  else if(btn1_state == BTN_LONG_PRESS)
		  {

		  }

		  break;

	  }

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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_HSE
                              |RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.MSICalibrationValue = RCC_MSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_MSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV1;
  RCC_OscInitStruct.PLL.PLLN = 24;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure the SYSCLKSource, HCLK, PCLK1 and PCLK2 clocks dividers
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK4|RCC_CLOCKTYPE_HCLK2
                              |RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.AHBCLK2Divider = RCC_SYSCLK_DIV2;
  RCC_ClkInitStruct.AHBCLK4Divider = RCC_SYSCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief Peripherals Common Clock Configuration
  * @retval None
  */
void PeriphCommonClock_Config(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  /** Initializes the peripherals clock
  */
  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_SMPS;
  PeriphClkInitStruct.SmpsClockSelection = RCC_SMPSCLKSOURCE_HSI;
  PeriphClkInitStruct.SmpsDivSelection = RCC_SMPSCLKDIV_RANGE1;

  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN Smps */

  /* USER CODE END Smps */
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
  hi2c1.Init.Timing = 0x10805D88;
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
  hspi1.Init.CLKPolarity = SPI_POLARITY_HIGH;
  hspi1.Init.CLKPhase = SPI_PHASE_2EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 7;
  hspi1.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi1.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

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
  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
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
  sConfigOC.Pulse = 5;
  sConfigOC.OCFastMode = TIM_OCFAST_ENABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_SET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.Pulse = 0;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.BreakFilter = 0;
  sBreakDeadTimeConfig.BreakAFMode = TIM_BREAK_AFMODE_INPUT;
  sBreakDeadTimeConfig.Break2State = TIM_BREAK2_DISABLE;
  sBreakDeadTimeConfig.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
  sBreakDeadTimeConfig.Break2Filter = 0;
  sBreakDeadTimeConfig.Break2AFMode = TIM_BREAK_AFMODE_INPUT;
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
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(USER_LED_GPIO_Port, USER_LED_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin : USER_LED_Pin */
  GPIO_InitStruct.Pin = USER_LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(USER_LED_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : SLAVE_1_INT_Pin SLAVE_2_INT_Pin SLAVE_3_INT_Pin */
  GPIO_InitStruct.Pin = SLAVE_1_INT_Pin|SLAVE_2_INT_Pin|SLAVE_3_INT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : BUTTON_Pin */
  GPIO_InitStruct.Pin = BUTTON_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(BUTTON_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI4_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI4_IRQn);

  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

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
