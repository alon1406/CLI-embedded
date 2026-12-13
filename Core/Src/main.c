/* USER CODE BEGIN Header */
/* Team: Alon Etos, Daniel Sultan */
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
#include <string.h>
#include "sevenseg.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define CMD_BUF_SIZE 32   /* 31 chars + '\0' */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

UART_HandleTypeDef hlpuart1;

TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim5;

/* USER CODE BEGIN PV */
static volatile uint8_t digit = 0; /* digit on 7SEG, 0..9 */
static volatile uint8_t isUp = 1; /* UP = 1, DOWN = 0 */
static uint8_t led6_on = 1; /* LED6 PWM running */
static volatile uint8_t debounce_busy = 0;
static const char MENU[] = "AfekaSTM32 - Command Menu\r\n"
		"SHOW X      Display a digit from 0 to 9\r\n"
		"UP          Count up on KEY1 presses\r\n"
		"DOWN        Count down on KEY1 presses\r\n"
		"RGB_R ON    Turn the red LED on\r\n"
		"RGB_R OFF   Turn the red LED off\r\n"
		"LED6 ON     Turn LED6 on at low brightness\r\n"
		"LED6 OFF    Turn LED6 off\r\n"
		"Type a command and press Enter.\r\n";
static uint8_t rx_ch; /* received byte */
static char command[CMD_BUF_SIZE]; /* command line buffer */
static uint8_t command_length = 0; /* how many chars are in command  */

static uint8_t overflow = 0; /* 1 = line too long, ignore until Enter */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ICACHE_Init(void);
static void MX_LPUART1_UART_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM5_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void) {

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
	MX_ICACHE_Init();
	MX_LPUART1_UART_Init();
	MX_TIM2_Init();
	MX_TIM5_Init();

	/* USER CODE BEGIN 2 */

	SevenSeg_ShowDigit(0); /* show 0 */

	HAL_GPIO_WritePin(RGB_R_GPIO_Port, RGB_R_Pin, GPIO_PIN_SET); /* red LED off (active low) */

	HAL_TIM_PWM_Start(&htim5, TIM_CHANNEL_3); /* LED6 on, 1kHz, 5% */

	HAL_UART_Transmit(&hlpuart1, MENU, sizeof(MENU) - 1, 100);

	HAL_UART_Transmit(&hlpuart1, "> ", sizeof("> ") - 1, 100);

	HAL_UART_Receive_IT(&hlpuart1, &rx_ch, 1); /* start first reception - without it no input at all */

	/* USER CODE END 2 */

	/* Infinite loop */
	/* USER CODE BEGIN WHILE */
	while (1) {
		/* USER CODE END WHILE */

		/* USER CODE BEGIN 3 */
	}
	/* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void) {
	RCC_OscInitTypeDef RCC_OscInitStruct = { 0 };
	RCC_ClkInitTypeDef RCC_ClkInitStruct = { 0 };

	/** Configure the main internal regulator output voltage
	 */
	if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE0)
			!= HAL_OK) {
		Error_Handler();
	}

	/** Initializes the RCC Oscillators according to the specified parameters
	 * in the RCC_OscInitTypeDef structure.
	 */
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
	RCC_OscInitStruct.MSIState = RCC_MSI_ON;
	RCC_OscInitStruct.MSICalibrationValue = RCC_MSICALIBRATION_DEFAULT;
	RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_MSI;
	RCC_OscInitStruct.PLL.PLLM = 1;
	RCC_OscInitStruct.PLL.PLLN = 55;
	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
	RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
	RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
		Error_Handler();
	}

	/** Initializes the CPU, AHB and APB buses clocks
	 */
	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
			| RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK) {
		Error_Handler();
	}
}

/**
 * @brief ICACHE Initialization Function
 * @param None
 * @retval None
 */
static void MX_ICACHE_Init(void) {

	/* USER CODE BEGIN ICACHE_Init 0 */

	/* USER CODE END ICACHE_Init 0 */

	/* USER CODE BEGIN ICACHE_Init 1 */

	/* USER CODE END ICACHE_Init 1 */

	/** Enable instruction cache in 1-way (direct mapped cache)
	 */
	if (HAL_ICACHE_ConfigAssociativityMode(ICACHE_1WAY) != HAL_OK) {
		Error_Handler();
	}
	if (HAL_ICACHE_Enable() != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN ICACHE_Init 2 */

	/* USER CODE END ICACHE_Init 2 */

}

/**
 * @brief LPUART1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_LPUART1_UART_Init(void) {

	/* USER CODE BEGIN LPUART1_Init 0 */

	/* USER CODE END LPUART1_Init 0 */

	/* USER CODE BEGIN LPUART1_Init 1 */

	/* USER CODE END LPUART1_Init 1 */
	hlpuart1.Instance = LPUART1;
	hlpuart1.Init.BaudRate = 115200;
	hlpuart1.Init.WordLength = UART_WORDLENGTH_8B;
	hlpuart1.Init.StopBits = UART_STOPBITS_1;
	hlpuart1.Init.Parity = UART_PARITY_NONE;
	hlpuart1.Init.Mode = UART_MODE_TX_RX;
	hlpuart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	hlpuart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
	hlpuart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
	hlpuart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
	hlpuart1.FifoMode = UART_FIFOMODE_DISABLE;
	if (HAL_UART_Init(&hlpuart1) != HAL_OK) {
		Error_Handler();
	}
	if (HAL_UARTEx_SetTxFifoThreshold(&hlpuart1, UART_TXFIFO_THRESHOLD_1_8)
			!= HAL_OK) {
		Error_Handler();
	}
	if (HAL_UARTEx_SetRxFifoThreshold(&hlpuart1, UART_RXFIFO_THRESHOLD_1_8)
			!= HAL_OK) {
		Error_Handler();
	}
	if (HAL_UARTEx_DisableFifoMode(&hlpuart1) != HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN LPUART1_Init 2 */

	/* USER CODE END LPUART1_Init 2 */

}

/**
 * @brief TIM2 Initialization Function
 * @param None
 * @retval None
 */
static void MX_TIM2_Init(void) {

	/* USER CODE BEGIN TIM2_Init 0 */

	/* USER CODE END TIM2_Init 0 */

	TIM_ClockConfigTypeDef sClockSourceConfig = { 0 };
	TIM_MasterConfigTypeDef sMasterConfig = { 0 };

	/* USER CODE BEGIN TIM2_Init 1 */

	/* USER CODE END TIM2_Init 1 */
	htim2.Instance = TIM2;
	htim2.Init.Prescaler = 11000 - 1;
	htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim2.Init.Period = 200 - 1;
	htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	if (HAL_TIM_Base_Init(&htim2) != HAL_OK) {
		Error_Handler();
	}
	sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
	if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK) {
		Error_Handler();
	}
	if (HAL_TIM_OnePulse_Init(&htim2, TIM_OPMODE_SINGLE) != HAL_OK) {
		Error_Handler();
	}
	sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
	sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
	if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig)
			!= HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN TIM2_Init 2 */

	/* USER CODE END TIM2_Init 2 */

}

/**
 * @brief TIM5 Initialization Function
 * @param None
 * @retval None
 */
static void MX_TIM5_Init(void) {

	/* USER CODE BEGIN TIM5_Init 0 */

	/* USER CODE END TIM5_Init 0 */

	TIM_ClockConfigTypeDef sClockSourceConfig = { 0 };
	TIM_MasterConfigTypeDef sMasterConfig = { 0 };
	TIM_OC_InitTypeDef sConfigOC = { 0 };

	/* USER CODE BEGIN TIM5_Init 1 */

	/* USER CODE END TIM5_Init 1 */
	htim5.Instance = TIM5;
	htim5.Init.Prescaler = 110 - 1;
	htim5.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim5.Init.Period = 1000 - 1;
	htim5.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	htim5.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	if (HAL_TIM_Base_Init(&htim5) != HAL_OK) {
		Error_Handler();
	}
	sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
	if (HAL_TIM_ConfigClockSource(&htim5, &sClockSourceConfig) != HAL_OK) {
		Error_Handler();
	}
	if (HAL_TIM_PWM_Init(&htim5) != HAL_OK) {
		Error_Handler();
	}
	sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
	sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
	if (HAL_TIMEx_MasterConfigSynchronization(&htim5, &sMasterConfig)
			!= HAL_OK) {
		Error_Handler();
	}
	sConfigOC.OCMode = TIM_OCMODE_PWM1;
	sConfigOC.Pulse = 50;
	sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
	sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
	if (HAL_TIM_PWM_ConfigChannel(&htim5, &sConfigOC, TIM_CHANNEL_3)
			!= HAL_OK) {
		Error_Handler();
	}
	/* USER CODE BEGIN TIM5_Init 2 */

	/* USER CODE END TIM5_Init 2 */
	HAL_TIM_MspPostInit(&htim5);

}

/**
 * @brief GPIO Initialization Function
 * @param None
 * @retval None
 */
static void MX_GPIO_Init(void) {
	GPIO_InitTypeDef GPIO_InitStruct = { 0 };
	/* USER CODE BEGIN MX_GPIO_Init_1 */

	/* USER CODE END MX_GPIO_Init_1 */

	/* GPIO Ports Clock Enable */
	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOF_CLK_ENABLE();
	__HAL_RCC_GPIOD_CLK_ENABLE();
	__HAL_RCC_GPIOG_CLK_ENABLE();
	HAL_PWREx_EnableVddIO2();
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOE_CLK_ENABLE();

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOF, SEG7_F_Pin | SEG7_G_Pin | SEG7_D_Pin | SEG7_E_Pin,
			GPIO_PIN_RESET);

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(RGB_R_GPIO_Port, RGB_R_Pin, GPIO_PIN_SET);

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOG, SEG7_B_Pin | SEG7_A_Pin, GPIO_PIN_RESET);

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(SEG7_C_GPIO_Port, SEG7_C_Pin, GPIO_PIN_RESET);

	/*Configure GPIO pins : SEG7_F_Pin SEG7_G_Pin SEG7_D_Pin SEG7_E_Pin */
	GPIO_InitStruct.Pin = SEG7_F_Pin | SEG7_G_Pin | SEG7_D_Pin | SEG7_E_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

	/*Configure GPIO pin : RGB_R_Pin */
	GPIO_InitStruct.Pin = RGB_R_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(RGB_R_GPIO_Port, &GPIO_InitStruct);

	/*Configure GPIO pins : SEG7_B_Pin SEG7_A_Pin */
	GPIO_InitStruct.Pin = SEG7_B_Pin | SEG7_A_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);

	/*Configure GPIO pin : KEY1_Pin */
	GPIO_InitStruct.Pin = KEY1_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	HAL_GPIO_Init(KEY1_GPIO_Port, &GPIO_InitStruct);

	/*Configure GPIO pin : SEG7_C_Pin */
	GPIO_InitStruct.Pin = SEG7_C_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(SEG7_C_GPIO_Port, &GPIO_InitStruct);

	/* EXTI interrupt init*/
	HAL_NVIC_SetPriority(EXTI9_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(EXTI9_IRQn);

	/* USER CODE BEGIN MX_GPIO_Init_2 */

	/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HAL_GPIO_EXTI_Falling_Callback(uint16_t GPIO_Pin) {
	if (GPIO_Pin == KEY1_Pin && debounce_busy == 0) {
		debounce_busy = 1; /*ignore bounce edges until the window ends */
		HAL_TIM_Base_Start_IT(&htim2); /* start 20 ms window */
	}
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
	if (htim->Instance == TIM2) {
		HAL_TIM_Base_Stop_IT(htim); /* reset HAL timer state so next Start_IT works */
		uint8_t Key1_Status = HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin);
		if (Key1_Status == 0) /* still pressed after 20ms = real press */
		{
			if (isUp == 1) /* UP */
				digit = (digit + 1) % 10; /* After 9 comes 0 ( 10 mod 10 = 0) */
			else
				/* DOWN */
				digit = (digit + 9) % 10; /* After 0 comes 9 ( 9 mod 10 = 9) */
			SevenSeg_ShowDigit(digit);
		}
		debounce_busy = 0; /* ready for next press */
	}
}
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance == LPUART1)
	{
		if (rx_ch == '\r' || rx_ch == '\n') /* Enter (CR or LF) */
		{
			if (overflow == 1) /* line was rejected (32nd char) */
			{
				overflow = 0; /* back to normal */
				HAL_UART_Transmit(&hlpuart1, "\r\n> ", sizeof("\r\n> ") - 1, 100);
			}
			else if (command_length > 0) /* line has a command */
			{
				command[command_length] = '\0'; /* make it a C string */
				HAL_UART_Transmit(&hlpuart1, "\r\n", sizeof("\r\n") - 1, 100);

				/* ALL OPTIONS FROM THE MENU */
				if (strcmp(command, "UP") == 0)
				{
					isUp = 1; /* direction is Up */
					HAL_UART_Transmit(&hlpuart1, "OK: UP\r\n", sizeof("OK: UP\r\n") - 1, 100);
				}
				else if (strcmp(command, "DOWN") == 0)
				{
					isUp = 0; /* direction is Down */
					HAL_UART_Transmit(&hlpuart1, "OK: DOWN\r\n", sizeof("OK: DOWN\r\n") - 1, 100);
				}
				else if (command_length == 6 && strncmp(command, "SHOW ", 5) == 0
						&& command[5] >= '0' && command[5] <= '9')
				{
					digit = command[5] - '0'; /* from ASCII to int  */
					SevenSeg_ShowDigit(digit);
					HAL_UART_Transmit(&hlpuart1, "OK: ", sizeof("OK: ") - 1, 100);
					HAL_UART_Transmit(&hlpuart1, command, strlen(command), 100);
					HAL_UART_Transmit(&hlpuart1, "\r\n", sizeof("\r\n") - 1, 100);
				}
				/* ---- LEDs ---- */
				else if (strcmp(command, "RGB_R ON") == 0)
				{
					HAL_GPIO_WritePin(RGB_R_GPIO_Port, RGB_R_Pin, GPIO_PIN_RESET); /* active low: on */
					HAL_UART_Transmit(&hlpuart1, "OK: RGB_R ON\r\n", sizeof("OK: RGB_R ON\r\n") - 1, 100);
				}
				else if (strcmp(command, "RGB_R OFF") == 0)
				{
					HAL_GPIO_WritePin(RGB_R_GPIO_Port, RGB_R_Pin, GPIO_PIN_SET); /* off */
					HAL_UART_Transmit(&hlpuart1, "OK: RGB_R OFF\r\n", sizeof("OK: RGB_R OFF\r\n") - 1, 100);
				}
				else if (strcmp(command, "LED6 ON") == 0)
				{
					if (led6_on == 0)
					{
						HAL_TIM_PWM_Start(&htim5, TIM_CHANNEL_3); /* restart PWM */
						led6_on = 1;
					}
					HAL_UART_Transmit(&hlpuart1, "OK: LED6 ON\r\n", sizeof("OK: LED6 ON\r\n") - 1, 100);
				}
				else if (strcmp(command, "LED6 OFF") == 0)
				{
					if (led6_on == 1)
					{
						HAL_TIM_PWM_Stop(&htim5, TIM_CHANNEL_3); /* stop PWM */
						led6_on = 0;
					}
					HAL_UART_Transmit(&hlpuart1, "OK: LED6 OFF\r\n", sizeof("OK: LED6 OFF\r\n") - 1, 100);
				}
				/* ---- end LEDs ---- */
				else
				{
					HAL_UART_Transmit(&hlpuart1, "INVALID\r\n", sizeof("INVALID\r\n") - 1, 100); /* invalid command */
				}

				command_length = 0; /* reset char count */
				HAL_UART_Transmit(&hlpuart1, "> ", sizeof("> ") - 1, 100);
			}

			/* else: command_length = 0  empty line - do nothing*/

		}
		else if (overflow == 0) /* regular char, line not rejected */
		{
			if (command_length < CMD_BUF_SIZE - 1) /* room left (max 31) */
			{
				command[command_length] = rx_ch; /* store */
				command_length++;
				HAL_UART_Transmit(&hlpuart1, &rx_ch, 1, 100); /* echo */
			}
			else /* this is the 32nd char */
			{
				HAL_UART_Transmit(&hlpuart1, "\r\nINVALID\r\n", sizeof("\r\nINVALID\r\n") - 1, 100);
				overflow = 1; /* ignore until Enter */
				command_length = 0; /* drop the line */
			}
		}

		/* else : overflow == 1 and not Enter: char is ignored until Enter */

		HAL_UART_Receive_IT(&hlpuart1, &rx_ch, 1); /* re-arm: HAL disables RX after each byte */
	}
}
/* USER CODE END 4 */

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void) {
	/* USER CODE BEGIN Error_Handler_Debug */
	/* User can add his own implementation to report the HAL error return state */
	__disable_irq();
	while (1) {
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
