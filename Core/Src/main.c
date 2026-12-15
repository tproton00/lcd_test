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
#include <stdio.h>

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
ADC_HandleTypeDef hadc1;

I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef hlpuart1;

TIM_HandleTypeDef htim2;

/* USER CODE BEGIN PV */

uint8_t rx_buffer[64];
volatile uint8_t rx_head = 0;
volatile uint8_t rx_tail = 0;
uint8_t char_count = 0;

uint8_t bit = 0;

uint8_t direction = 0;
uint8_t count = 0;
uint8_t czekam_na_jasnosc = 0;
uint8_t nowa_jasnosc = 0;
uint32_t ostatni_znak_czas = 0;
uint8_t escape = 0;

// uint8_t count = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_LPUART1_UART_Init(void);
static void MX_TIM2_Init(void);
static void MX_ADC1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
#define LCD_ADDR (0x27 << 1)

void LCD_Send_Cmd(uint8_t cmd)
{
    uint8_t data_u = (cmd & 0xF0);        // Starsze 4 bity
    uint8_t data_l = ((cmd << 4) & 0xF0); // Młodsze 4 bity
    uint8_t data_t[4];

    // EN = 1, RS = 0, Podświetlenie (0x08) = 1 -> 0x0C
    // EN = 0, RS = 0, Podświetlenie (0x08) = 1 -> 0x08
    data_t[0] = data_u | 0x0C;
    data_t[1] = data_u | 0x08;
    data_t[2] = data_l | 0x0C;
    data_t[3] = data_l | 0x08;

    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, data_t, 4, 100);
}

void LCD_Send_Data(uint8_t data)
{
    uint8_t data_u = (data & 0xF0);
    uint8_t data_l = ((data << 4) & 0xF0);
    uint8_t data_t[4];

    // EN = 1, RS = 1, Podświetlenie (0x08) = 1 -> 0x0D
    // EN = 0, RS = 1, Podświetlenie (0x08) = 1 -> 0x09
    data_t[0] = data_u | 0x0D;
    data_t[1] = data_u | 0x09;
    data_t[2] = data_l | 0x0D;
    data_t[3] = data_l | 0x09;

    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, data_t, 4, 100);
}

void LCD_Init(void)
{
    HAL_Delay(50);
    LCD_Send_Cmd(0x30);
    HAL_Delay(5);
    LCD_Send_Cmd(0x30);
    HAL_Delay(1);
    LCD_Send_Cmd(0x30);
    HAL_Delay(10);
    LCD_Send_Cmd(0x20); // Tryb 4-bitowy
    HAL_Delay(10);

    LCD_Send_Cmd(0x28); // 2 linie, matryca 5x8
    HAL_Delay(1);
    LCD_Send_Cmd(0x08); // Wyłącz ekran
    HAL_Delay(1);
    LCD_Send_Cmd(0x01); // Wyczyść ekran
    HAL_Delay(2);
    LCD_Send_Cmd(0x06); // Przesuwaj kursor w prawo
    HAL_Delay(1);
    LCD_Send_Cmd(0x0C); // Włącz ekran, ukryj kursor
}

void LCD_Send_String(char *str)
{
    while (*str) LCD_Send_Data(*str++);
}

/* void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == LPUART1)
    {
        rx_buffer[rx_head] = rx_byte;
        rx_head = (rx_head + 1) % 64;
        HAL_UART_Receive_IT(&hlpuart1, &rx_byte, 1);
    }
} */

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == LPUART1)
    {
        rx_head = (rx_head + 1) % 64;
        HAL_UART_Receive_IT(&hlpuart1, &rx_buffer[rx_head], 1);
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
  MX_LPUART1_UART_Init();
  MX_TIM2_Init();
  MX_ADC1_Init();
  /* USER CODE BEGIN 2 */

//  uint8_t all_low = 0x00;
//  uint8_t all_high = 0x80;
  bit = 3;

  HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);


  LCD_Init();
//  HAL_UART_Receive_IT(&hlpuart1, &rx_byte, 1);
  HAL_UART_Receive_IT(&hlpuart1, &rx_buffer[0], 1);

/*  LCD_Send_Cmd(0x80); // Ustaw kursor na początku 1. linii
  LCD_Send_String("Hello ToMaSz!");

  LCD_Send_Cmd(0xC0); // Ustaw kursor na początku 2. linii
  LCD_Send_String("STM32 dziala!");
*/

  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

	  HAL_ADC_Start(&hadc1);
	  HAL_ADC_PollForConversion(&hadc1, 100);
	  uint32_t adc_raw = HAL_ADC_GetValue(&hadc1);
	  HAL_ADC_Stop(&hadc1);
	  char wolty[40];
	  char temp[40];


	  uint32_t napiecie_mv = (adc_raw * 3300) / 4095;
	  uint32_t temp_c = ((napiecie_mv-2747)/2);

	  sprintf(wolty,"spadek nap.: %lumV", napiecie_mv);
	  sprintf(temp,"temperatura: %lu\xDF""C", temp_c),
	  LCD_Send_Cmd(0x80); // Ustaw kursor na początek 1. linii (żeby tekst nie uciekał dalej)
	  LCD_Send_String(wolty);

	  LCD_Send_Cmd(0xC0); // Ustaw kursor na początek 1. linii (żeby tekst nie uciekał dalej)
	  LCD_Send_String(temp);
	  HAL_Delay(500);     // Odświeżaj wynik co pół sekundy

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

/*	    uint8_t znak;

	    // Wyczyść ewentualny błąd przepełnienia (Overrun), gdyby znaki przyszły za szybko
	    __HAL_UART_CLEAR_OREFLAG(&hlpuart1);

	    if (HAL_UART_Receive(&hlpuart1, &znak, 1, 10) == HAL_OK)
	    {
	        if (znak == '#') // Znak '#' wyczyści ekran (zamiast Entera!)
	        {
	            LCD_Send_Cmd(0x01);
	            LCD_Send_Cmd(0x80);
	        }
	        else if (znak != '\r' && znak != '\n') // Ignoruj Entery, żeby nie kasowały tekstu
	        {
	            LCD_Send_Data(znak);
	        }
	    }

*/
/*	  uint8_t msg[] = "Hello Linux!\r\n";
	  HAL_UART_Transmit(&hlpuart1, msg, 14, 100);
	  HAL_Delay(1000); */

/*	  while (rx_tail != rx_head)
	  {
	      uint8_t znak = rx_buffer[rx_tail];
	      rx_tail = (rx_tail + 1) % 64;

	      if (znak == '#') // Znak '#' czyści ekran i wraca na początek
	      {
	          LCD_Send_Cmd(0x01);
	          LCD_Send_Cmd(0x80);
	      }
	      else if (znak != '\r' && znak != '\n')
	      {
	          LCD_Send_Data(znak);
	      }
	  } */

	  while (rx_tail != rx_head)
	  {
		    uint8_t znak = rx_buffer[rx_tail];
		    rx_tail = (rx_tail + 1) % 64;
		    ostatni_znak_czas = HAL_GetTick();

		    if (czekam_na_jasnosc == 1)
		    {
				if (znak >= '0' && znak <= '9')
				{
					nowa_jasnosc = nowa_jasnosc * 10 + (znak - '0');
				}
				else // Jeśli przyszedł np. '\n' albo '#', od razu zakończ!
				{
					if (nowa_jasnosc > 100) nowa_jasnosc = 100;
					__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, nowa_jasnosc);
					czekam_na_jasnosc = 0;
				}
		    }
		    else
		    {
		    	if (znak == 0x01) escape = 1;
		    	else
		    	{
					if (znak == '#'  && escape == 0)
					{
						LCD_Send_Cmd(0x01);
						HAL_Delay(5);
						LCD_Send_Cmd(0x80);
						char_count = 0;
					}
					else if (znak == '%'  && escape == 0)
					{
		//		        LCD_Send_Cmd(0x01);
		//		        HAL_Delay(5);
						LCD_Send_Cmd(0xC0);
		//		        char_count = 0;
						char_count = 16;
					}
					else if (znak == '*' && escape == 0)
					{
						czekam_na_jasnosc = 1;
						nowa_jasnosc = 0;
					}
					else if (znak >= 32 && znak <= 126) // Tylko czytelne znaki ASCII!
					{
		//		        if (char_count == 16) LCD_Send_Cmd(0xC0);
						LCD_Send_Data(znak);
						char_count++;
					}
					escape = 0;
		    	}
		    }
		    count = 0;
		    direction = 0;
	  }

	  // Poza pętlą while: jeśli minęło > 5 ms bez nowych znaków, zatwierdź jasność!
	  if (czekam_na_jasnosc == 1 && (HAL_GetTick() - ostatni_znak_czas) > 5)
	  {
	      if (nowa_jasnosc > 100) nowa_jasnosc = 100;
	      __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, nowa_jasnosc);
	      czekam_na_jasnosc = 0;
	  }


	  if (char_count > 16)
	  {
		  if (count == char_count-16+1)
		  {
//			  LCD_Send_Cmd(0x02);
			  direction = 1;
			  HAL_Delay(1000);
			  count--;
		  } else if (count == 0)
		  {
			  direction = 0;
			  HAL_Delay(1000);
			  count++;
		  } else
		  {
			  if (direction == 0)
			  {
				  LCD_Send_Cmd(0x18);
				  count++;
			  } else
			  {
				  LCD_Send_Cmd(0x1C);
			  	  count--;
			  }
			  HAL_Delay(300);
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

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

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
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_MultiModeTypeDef multimode = {0};
  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.GainCompensation = 0;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc1.Init.LowPowerAutoWait = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  hadc1.Init.OversamplingMode = DISABLE;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure the ADC multi-mode
  */
  multimode.Mode = ADC_MODE_INDEPENDENT;
  if (HAL_ADCEx_MultiModeConfigChannel(&hadc1, &multimode) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_2;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_247CYCLES_5;
  sConfig.SingleDiff = ADC_SINGLE_ENDED;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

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
  hi2c1.Init.Timing = 0x00503D58;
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
  * @brief LPUART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_LPUART1_UART_Init(void)
{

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
  if (HAL_UART_Init(&hlpuart1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&hlpuart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&hlpuart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&hlpuart1) != HAL_OK)
  {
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
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 16-1;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 99;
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
  if (HAL_TIM_PWM_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */
  HAL_TIM_MspPostInit(&htim2);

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
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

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
