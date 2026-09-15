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

/*
 *  @file   : main.c
 *  @brief  :  This file contains the functionality of displaying patterns on LEDs.
 *             10 LEDs are connected to GPIOB.0 to GPIOB.9. The sequence display is
 *             controlled using 3 push buttons connected to GPIOA.0, GPIOA.1 and
 *             GPIOA.4
 *             checkButtonState() functions polls for the state of the buttons.
 *             When BUTTON_1 is pressed, the sequence 1 will be displayed in binary
 *             format.
 *             When BUTTON_2 is pressed, the sequence 2(Fibonacci sequence) will be displayed in binary
 *             format.
 *             When BUTTON_3 is pressed, the sequence 3 will be displayed.
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdint.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
#define NUM_LED 10
#define BUTTON_1 GPIO_PIN_0
#define BUTTON_2 GPIO_PIN_1
#define BUTTON_3 GPIO_PIN_4
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
GPIO_InitTypeDef GPIO_InitStruct = {0};
uint32_t term1 = 0, term2 = 0, term3 = 1;
uint16_t numTerms = 5;
volatile uint8_t buttonPressed = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

/// @brief This function is used to poll for the button state.
/// @param  *None
// void checkButtonState(void);

/// @brief Handler for interrupts raiised by button press
/// @param GPIO Pin to which the button is connected
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);

/// @brief This function is used for blinking the LEDs to indicate the start of a sequence
///        when a button is pressed
/// @param count The number of LEDs to blink
void blinkLEDs(uint8_t count);

/// @brief This function dislays the sequence 1 in binary format.
///        The sequence follows the rule that current term is the sum of its previous 3 terms.
///        The initial 3 terms are 0, 0 and 1.
/// @param  *None
void sequence_1(void);

/// @brief This function dislays the sequence 2 in binary format.
///        The sequence follows the rule that current term is the sum of its previous 2 terms.
///        The initial 2 terms are 0 and 1. This is also known as Fibonacci Series
/// @param  *None
void sequence_2(void);

/// @brief This function dislays the sequence 3.
///        LEDs are turned ON one by one. After some delay, LEDs are turned OFF one by one.
/// @param  GPIOx. GPIO port used for the output. In this case it is GPIOB
void sequence_3(GPIO_TypeDef *GPIOx);

/// @brief This function is used to display the numbers in binary format on LEDs
/// @param GPIOx The GPIO port to which the LEDs are connected
/// @param value The number to be displayed on the LEDs
void displayPattern(GPIO_TypeDef *GPIOx, uint32_t value);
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

  /*Initialization of EXTI for PA0, PA1, PA4*/
  HAL_NVIC_SetPriority(EXTI0_IRQn, 2, 0);
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);

  HAL_NVIC_SetPriority(EXTI1_IRQn, 2, 0);
  HAL_NVIC_EnableIRQ(EXTI1_IRQn);

  HAL_NVIC_SetPriority(EXTI4_IRQn, 2, 0);
  HAL_NVIC_EnableIRQ(EXTI4_IRQn);
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
      switch(buttonPressed)
      {
          case 1:
              buttonPressed = 0;
              blinkLEDs(1);
              sequence_1();
              break;

          case 2:
              buttonPressed = 0;
              blinkLEDs(1);
              sequence_2();
              break;

          case 3:
              buttonPressed = 0;
              blinkLEDs(1);
              sequence_3(GPIOB);
              break;

          default:
              break;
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
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
   * in the RCC_OscInitTypeDef structure.
   */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
   */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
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
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9, GPIO_PIN_RESET);

  /*Configure GPIO pins : PA0 PA1 PA4 */
  GPIO_InitStruct.Pin = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;  
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB0 PB1 PB2 PB3
                           PB4 PB5 PB6 PB7
                           PB8 PB9 */
  GPIO_InitStruct.Pin = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

void sequence_1(void)
{
	   uint32_t term1 = 0;
	    uint32_t term2 = 0;
	    uint32_t term3 = 1;
	    uint32_t nextTerm;
	    uint16_t terms = 10;

	    displayPattern(GPIOB, term1);
	    HAL_Delay(500);

	    if(buttonPressed != 0)
	        return;

	    displayPattern(GPIOB, term2);
	    HAL_Delay(500);

	    if(buttonPressed != 0)
	        return;

	    displayPattern(GPIOB, term3);
	    HAL_Delay(500);

	    if(buttonPressed != 0)
	        return;

	    terms = terms - 3;

	    while(terms > 0)
	    {
	        if(buttonPressed != 0)
	            return;

	        nextTerm = term1 + term2 + term3;

	        term1 = term2;
	        term2 = term3;
	        term3 = nextTerm;

	        displayPattern(GPIOB, nextTerm);

	        HAL_Delay(500);

	        if(buttonPressed != 0)
	            return;

	        terms--;
	    }
}

void sequence_2(void)
{
    uint32_t term1 = 0;
    uint32_t term2 = 1;
    uint32_t nextTerm;
    uint16_t terms = 10;

    displayPattern(GPIOB, term1);
    HAL_Delay(500);

    if(buttonPressed != 0)
        return;

    displayPattern(GPIOB, term2);
    HAL_Delay(500);

    if(buttonPressed != 0)
        return;

    terms = terms - 2;

    while(terms > 0)
    {
        if(buttonPressed != 0)
            return;

        nextTerm = term1 + term2;

        term1 = term2;
        term2 = nextTerm;

        displayPattern(GPIOB, nextTerm);

        HAL_Delay(500);

        if(buttonPressed != 0)
            return;

        terms--;
    }
}


void sequence_3(GPIO_TypeDef *GPIOx)
{
    uint8_t i;

    for(i = 0; i < NUM_LED; i++)
    {
        if(buttonPressed != 0)
            return;

        HAL_GPIO_WritePin(GPIOx, (GPIO_PIN_0 << i), GPIO_PIN_SET);
        HAL_Delay(50);
    }

    HAL_Delay(100);

    for(i = 0; i < NUM_LED; i++)
    {
        if(buttonPressed != 0)
            return;

        HAL_GPIO_WritePin(GPIOx, (GPIO_PIN_0 << i), GPIO_PIN_RESET);
        HAL_Delay(50);
    }
}


void displayPattern(GPIO_TypeDef *GPIOx, uint32_t value)
{
  uint32_t temp = 0;

  temp = GPIOx->ODR;
  temp = temp & ~((0x01 << NUM_LED) - 1);
  temp = temp | value;
  GPIOx->ODR = temp;
}

void blinkLEDs(uint8_t count)
{
  for (uint8_t i = 0; i < count; i++)
  {
    HAL_GPIO_WritePin(GPIOB, (0x01 << i), GPIO_PIN_SET);
  }
  HAL_Delay(200);
  for (uint8_t i = 0; i < count; i++)
  {
    HAL_GPIO_WritePin(GPIOB, (0x01 << i), GPIO_PIN_RESET);
  }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if(GPIO_Pin == GPIO_PIN_0)
        buttonPressed = 1;

    else if(GPIO_Pin == GPIO_PIN_1)
        buttonPressed = 2;

    else if(GPIO_Pin == GPIO_PIN_4)
        buttonPressed = 3;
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
