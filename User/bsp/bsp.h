/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : bsp.h
  * @brief          : Header for bsp.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024.12.10 STMicroelectronics.
  * All rights reserved.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __BSP_H__
#define __BSP_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

#include "main.h"
#include "delay.h"
#include "fm24cl04.h"
#include "cmd_queue.h"
#include "usart.h"
#include "flash.h"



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

/* USER CODE BEGIN EFP */
void bsp_config(void);
void SendChar(uint8_t t);
void SendChar_slave(uint8_t t);

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define SLAVE_NUM 11 //从机数量

extern uint16_t ad_value[13];
extern uint8_t slave_tx_data[SLAVE_NUM][4];//从机数据
extern uint8_t slave_index;
extern uint8_t slave_rx_data[SLAVE_NUM][32];
extern uint16_t flash_temp[64] ;
extern uint32_t flash_data[32];
extern uint8_t tx_check[SLAVE_NUM];
extern uint8_t online_num;//在线数量

#ifdef __cplusplus
}
#endif

#endif /* __BSP_H__ */

