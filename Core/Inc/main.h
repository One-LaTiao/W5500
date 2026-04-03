/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define led_on_Pin GPIO_PIN_2
#define led_on_GPIO_Port GPIOA
#define led_off_Pin GPIO_PIN_3
#define led_off_GPIO_Port GPIOA
#define w35signal_Pin GPIO_PIN_5
#define w35signal_GPIO_Port GPIOA
#define w30signal_Pin GPIO_PIN_6
#define w30signal_GPIO_Port GPIOA
#define w20signal_Pin GPIO_PIN_7
#define w20signal_GPIO_Port GPIOA
#define W5500_REST_Pin GPIO_PIN_1
#define W5500_REST_GPIO_Port GPIOB
#define W5500_CS_Pin GPIO_PIN_12
#define W5500_CS_GPIO_Port GPIOB
#define W5500_INIT_Pin GPIO_PIN_6
#define W5500_INIT_GPIO_Port GPIOC
#define bcd2_1_Pin GPIO_PIN_7
#define bcd2_1_GPIO_Port GPIOC
#define bcd2_4_Pin GPIO_PIN_8
#define bcd2_4_GPIO_Port GPIOC
#define bcd2_2_Pin GPIO_PIN_9
#define bcd2_2_GPIO_Port GPIOC
#define bcd2_3_Pin GPIO_PIN_8
#define bcd2_3_GPIO_Port GPIOA
#define call_off_Pin GPIO_PIN_10
#define call_off_GPIO_Port GPIOC
#define led1_Pin GPIO_PIN_12
#define led1_GPIO_Port GPIOC
#define bcd1_1_Pin GPIO_PIN_2
#define bcd1_1_GPIO_Port GPIOD
#define bcd1_3_Pin GPIO_PIN_3
#define bcd1_3_GPIO_Port GPIOB
#define bcd1_4_Pin GPIO_PIN_4
#define bcd1_4_GPIO_Port GPIOB
#define bcd1_2_Pin GPIO_PIN_5
#define bcd1_2_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
