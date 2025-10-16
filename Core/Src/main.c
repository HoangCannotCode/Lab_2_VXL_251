/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "SoftwareTimer.h"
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
TIM_HandleTypeDef htim2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM2_Init(void);
/* USER CODE BEGIN PFP */

const int maxLed = 4;
int indexLed = 0;
int ledBuffer[4] = {1, 2, 3, 0};
/*
00000000
01111100
00010010
00010001
00010001
00010010
01111100
00000000
*/
const int maxMatrix = 8;
int indexMatrix = 0;
uint8_t matrixBuffer[8] = {
		0x00,
		0x7C,
		0x12,
		0x11,
		0x11,
		0x12,
		0x7C,
		0x00
};
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void updateMatrixBuffer() {
	uint8_t trunggian = matrixBuffer[0];
	for(int i = 0; i < 7; i++) {
		matrixBuffer[i] = matrixBuffer[i + 1];
	}
	matrixBuffer[7] = trunggian;
}

void updateMatrix(int index){
    HAL_GPIO_WritePin(COL_Port, ENM0_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(COL_Port, ENM1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(COL_Port, ENM2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(COL_Port, ENM3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(COL_Port, ENM4_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(COL_Port, ENM5_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(COL_Port, ENM6_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(COL_Port, ENM7_Pin, GPIO_PIN_SET);

    uint8_t row_data = matrixBuffer[index];
    HAL_GPIO_WritePin(ROW_Port, ROW0_Pin, (row_data & 0x01) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(ROW_Port, ROW1_Pin, (row_data & 0x02) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(ROW_Port, ROW2_Pin, (row_data & 0x04) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(ROW_Port, ROW3_Pin, (row_data & 0x08) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(ROW_Port, ROW4_Pin, (row_data & 0x10) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(ROW_Port, ROW5_Pin, (row_data & 0x20) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(ROW_Port, ROW6_Pin, (row_data & 0x40) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(ROW_Port, ROW7_Pin, (row_data & 0x80) ? GPIO_PIN_RESET : GPIO_PIN_SET);

    switch (index){
        case 0:
            HAL_GPIO_WritePin(COL_Port, ENM0_Pin, GPIO_PIN_RESET);
            break;
        case 1:
            HAL_GPIO_WritePin(COL_Port, ENM1_Pin, GPIO_PIN_RESET);
            break;
        case 2:
            HAL_GPIO_WritePin(COL_Port, ENM2_Pin, GPIO_PIN_RESET);
            break;
        case 3:
            HAL_GPIO_WritePin(COL_Port, ENM3_Pin, GPIO_PIN_RESET);
            break;
        case 4:
            HAL_GPIO_WritePin(COL_Port, ENM4_Pin, GPIO_PIN_RESET);
            break;
        case 5:
            HAL_GPIO_WritePin(COL_Port, ENM5_Pin, GPIO_PIN_RESET);
            break;
        case 6:
            HAL_GPIO_WritePin(COL_Port, ENM6_Pin, GPIO_PIN_RESET);
            break;
        case 7:
            HAL_GPIO_WritePin(COL_Port, ENM7_Pin, GPIO_PIN_RESET);
            break;
        default:
            break;
    }
}

void display7SEG(int num) {
	if(num == 0) {
		//Display 0
		HAL_GPIO_WritePin(NumberPort, APin, ON);
		HAL_GPIO_WritePin(NumberPort, BPin, ON);
		HAL_GPIO_WritePin(NumberPort, CPin, ON);
		HAL_GPIO_WritePin(NumberPort, DPin, ON);
		HAL_GPIO_WritePin(NumberPort, EPin, ON);
		HAL_GPIO_WritePin(NumberPort, FPin, ON);
		HAL_GPIO_WritePin(NumberPort, GPin, OFF);
	} else if(num == 1) {
		//Display 1
		HAL_GPIO_WritePin(NumberPort, APin, OFF);
		HAL_GPIO_WritePin(NumberPort, BPin, ON);
		HAL_GPIO_WritePin(NumberPort, CPin, ON);
		HAL_GPIO_WritePin(NumberPort, DPin, OFF);
		HAL_GPIO_WritePin(NumberPort, EPin, OFF);
		HAL_GPIO_WritePin(NumberPort, FPin, OFF);
		HAL_GPIO_WritePin(NumberPort, GPin, OFF);
	} else if(num == 2) {
		//Display 2
		HAL_GPIO_WritePin(NumberPort, APin, ON);
		HAL_GPIO_WritePin(NumberPort, BPin, ON);
		HAL_GPIO_WritePin(NumberPort, CPin, OFF);
		HAL_GPIO_WritePin(NumberPort, DPin, ON);
		HAL_GPIO_WritePin(NumberPort, EPin, ON);
		HAL_GPIO_WritePin(NumberPort, FPin, OFF);
		HAL_GPIO_WritePin(NumberPort, GPin, ON);
	} else if(num == 3) {
		//Display 3
		HAL_GPIO_WritePin(NumberPort, APin, ON);
		HAL_GPIO_WritePin(NumberPort, BPin, ON);
		HAL_GPIO_WritePin(NumberPort, CPin, ON);
		HAL_GPIO_WritePin(NumberPort, DPin, ON);
		HAL_GPIO_WritePin(NumberPort, EPin, OFF);
		HAL_GPIO_WritePin(NumberPort, FPin, OFF);
		HAL_GPIO_WritePin(NumberPort, GPin, ON);
	} else if(num == 4) {
		//Display 4
		HAL_GPIO_WritePin(NumberPort, APin, OFF);
		HAL_GPIO_WritePin(NumberPort, BPin, ON);
		HAL_GPIO_WritePin(NumberPort, CPin, ON);
		HAL_GPIO_WritePin(NumberPort, DPin, OFF);
		HAL_GPIO_WritePin(NumberPort, EPin, OFF);
		HAL_GPIO_WritePin(NumberPort, FPin, ON);
		HAL_GPIO_WritePin(NumberPort, GPin, ON);
	} else if(num == 5) {
		//Display 5
		HAL_GPIO_WritePin(NumberPort, APin, ON);
		HAL_GPIO_WritePin(NumberPort, BPin, OFF);
		HAL_GPIO_WritePin(NumberPort, CPin, ON);
		HAL_GPIO_WritePin(NumberPort, DPin, ON);
		HAL_GPIO_WritePin(NumberPort, EPin, OFF);
		HAL_GPIO_WritePin(NumberPort, FPin, ON);
		HAL_GPIO_WritePin(NumberPort, GPin, ON);
	} else if(num == 6) {
		//Display 6
		HAL_GPIO_WritePin(NumberPort, APin, ON);
		HAL_GPIO_WritePin(NumberPort, BPin, OFF);
		HAL_GPIO_WritePin(NumberPort, CPin, ON);
		HAL_GPIO_WritePin(NumberPort, DPin, ON);
		HAL_GPIO_WritePin(NumberPort, EPin, ON);
		HAL_GPIO_WritePin(NumberPort, FPin, ON);
		HAL_GPIO_WritePin(NumberPort, GPin, ON);
	} else if(num == 7) {
		//Display 7
		HAL_GPIO_WritePin(NumberPort, APin, ON);
		HAL_GPIO_WritePin(NumberPort, BPin, ON);
		HAL_GPIO_WritePin(NumberPort, CPin, ON);
		HAL_GPIO_WritePin(NumberPort, DPin, OFF);
		HAL_GPIO_WritePin(NumberPort, EPin, OFF);
		HAL_GPIO_WritePin(NumberPort, FPin, OFF);
		HAL_GPIO_WritePin(NumberPort, GPin, OFF);
	} else if(num == 8) {
		//Display 8
		HAL_GPIO_WritePin(NumberPort, APin, ON);
		HAL_GPIO_WritePin(NumberPort, BPin, ON);
		HAL_GPIO_WritePin(NumberPort, CPin, ON);
		HAL_GPIO_WritePin(NumberPort, DPin, ON);
		HAL_GPIO_WritePin(NumberPort, EPin, ON);
		HAL_GPIO_WritePin(NumberPort, FPin, ON);
		HAL_GPIO_WritePin(NumberPort, GPin, ON);
	} else if(num == 9) {
		//Display 9
		HAL_GPIO_WritePin(NumberPort, APin, ON);
		HAL_GPIO_WritePin(NumberPort, BPin, ON);
		HAL_GPIO_WritePin(NumberPort, CPin, ON);
		HAL_GPIO_WritePin(NumberPort, DPin, ON);
		HAL_GPIO_WritePin(NumberPort, EPin, OFF);
		HAL_GPIO_WritePin(NumberPort, FPin, ON);
		HAL_GPIO_WritePin(NumberPort, GPin, ON);
	} else {
		HAL_GPIO_WritePin(NumberPort, APin, ON);
		HAL_GPIO_WritePin(NumberPort, BPin, OFF);
		HAL_GPIO_WritePin(NumberPort, CPin, OFF);
		HAL_GPIO_WritePin(NumberPort, DPin, OFF);
		HAL_GPIO_WritePin(NumberPort, EPin, OFF);
		HAL_GPIO_WritePin(NumberPort, FPin, OFF);
		HAL_GPIO_WritePin(NumberPort, GPin, OFF);
	}
}

void update7SEG(int index) {
	display7SEG(ledBuffer[index]);
	switch(index) {
		case 0:
			HAL_GPIO_WritePin(PNP_Port, EN0_Pin, ON);
			HAL_GPIO_WritePin(PNP_Port, EN1_Pin, OFF);
			HAL_GPIO_WritePin(PNP_Port, EN2_Pin, OFF);
			HAL_GPIO_WritePin(PNP_Port, EN3_Pin, OFF);
			break;
		case 1:
			HAL_GPIO_WritePin(PNP_Port, EN0_Pin, OFF);
			HAL_GPIO_WritePin(PNP_Port, EN1_Pin, ON);
			HAL_GPIO_WritePin(PNP_Port, EN2_Pin, OFF);
			HAL_GPIO_WritePin(PNP_Port, EN3_Pin, OFF);
			break;
		case 2:
			HAL_GPIO_WritePin(PNP_Port, EN0_Pin, OFF);
			HAL_GPIO_WritePin(PNP_Port, EN1_Pin, OFF);
			HAL_GPIO_WritePin(PNP_Port, EN2_Pin, ON);
			HAL_GPIO_WritePin(PNP_Port, EN3_Pin, OFF);
			break;
		case 3:
			HAL_GPIO_WritePin(PNP_Port, EN0_Pin, OFF);
			HAL_GPIO_WritePin(PNP_Port, EN1_Pin, OFF);
			HAL_GPIO_WritePin(PNP_Port, EN2_Pin, OFF);
			HAL_GPIO_WritePin(PNP_Port, EN3_Pin, ON);
			break;
	}
}

uint8_t ledCounter = 0;
void displayTime() {
	if(ledCounter >= 4) {
		ledCounter = 0;
	}
	update7SEG(ledCounter);
	ledCounter++;
}

void updateClockBuffer(int hour, int minute) {
	ledBuffer[0] = hour / 10;
	ledBuffer[1] = hour % 10;
	ledBuffer[2] = minute / 10;
	ledBuffer[3] = minute % 10;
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
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_Base_Start_IT(&htim2);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  int hour = 23, minute = 59, second = 54, index = 0;
  setTimer1(250);
  setTimer2(1000);
  setTimer3(1000);
  setTimer4(15);
  while (1)
  {
	if(timerFlag1 == 1) {
		setTimer1(250);
		HAL_GPIO_TogglePin(DOT_GPIO_Port, DOT_Pin);
		second++;
		if(second >= 60) {
			second = 0;
			minute++;
		}
		if(minute >= 60) {
			minute = 0;
			hour++;
		}
		if(hour >= 24) {
			hour = 0;
		}
		updateClockBuffer(hour, minute);
	}

	if(timerFlag2 == 1) {
		setTimer2(60);
		displayTime();
	}

	if(timerFlag3 == 1) {
		updateMatrixBuffer();
		setTimer3(1000);
	}

	if(timerFlag4 == 1) {
		index++;
		updateMatrix(index);
		if(index >= 8) {
			index = 0;
		}
		setTimer4(15);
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
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 799;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 9;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, ENM0_Pin|ENM1_Pin|DOT_Pin|TEST_Pin
                          |EN0_Pin|EN1_Pin|EN2_Pin|EN3_Pin
                          |ENM2_Pin|ENM3_Pin|ENM4_Pin|ENM5_Pin
                          |ENM6_Pin|ENM7_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, A_Pin|B_Pin|C_Pin|D_Pin|E_Pin|F_Pin|G_Pin, GPIO_PIN_RESET);

  HAL_GPIO_WritePin(GPIOB, ROW0_Pin|ROW1_Pin|ROW2_Pin|ROW3_Pin|ROW4_Pin|ROW5_Pin|ROW6_Pin|ROW7_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : ENM0_Pin ENM1_Pin DOT_Pin TEST_Pin
                           EN0_Pin EN1_Pin EN2_Pin EN3_Pin
                           ENM2_Pin ENM3_Pin ENM4_Pin ENM5_Pin
                           ENM6_Pin ENM7_Pin */
  GPIO_InitStruct.Pin = ENM0_Pin|ENM1_Pin|DOT_Pin|TEST_Pin
                          |EN0_Pin|EN1_Pin|EN2_Pin|EN3_Pin
                          |ENM2_Pin|ENM3_Pin|ENM4_Pin|ENM5_Pin
                          |ENM6_Pin|ENM7_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : A_Pin B_Pin C_Pin ROW2_Pin
                           ROW3_Pin ROW4_Pin ROW5_Pin ROW6_Pin
                           ROW7_Pin D_Pin E_Pin F_Pin
                           G_Pin ROW0_Pin ROW1_Pin */
  GPIO_InitStruct.Pin = A_Pin|B_Pin|C_Pin|ROW2_Pin
                          |ROW3_Pin|ROW4_Pin|ROW5_Pin|ROW6_Pin
                          |ROW7_Pin|D_Pin|E_Pin|F_Pin
                          |G_Pin|ROW0_Pin|ROW1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef*htim) {
	timerRun();
}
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
