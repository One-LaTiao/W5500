#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "wiz_platform.h"
#include "wizchip_conf.h"
#include "wiz_interface.h"
#include "dhcp.h"
#include "spi.h"

extern SPI_HandleTypeDef hspi2;

void debug_usart_init(void){}


//int fputc(int ch, FILE *f)
//{
//    /* Redirect c library function ////////////printf to USART1 */
//    USART1->SR;
//    USART_SendData(USART1, (uint8_t) ch);

//    /* Wait for delivery to complete */
//    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);

//    return (ch);
//}


/* Redirecting the C library function scanf to USART1 */
//int fgetc(FILE *f)
//{
//    /* Waiting for USART1 to enter data */
//    while (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) == RESET);

//    return (int)USART_ReceiveData(USART1);
//}

/*
 * TIM_Period / Auto Reload Register(ARR) = 1000   TIM_Prescaler--71 
 * interrupt period = 1/(72MHZ /72) * 1000 = 1ms
 *
 * TIMxCLK/CK_PSC --> TIMxCNT --> TIM_Period(ARR) --> TIMxCNT reset to 0 to restart counting
 */
void wiz_timer_init(void){}
void wiz_spi_init(void){}
void wiz_rst_int_init(void){}

/**
 * @brief   delay init
 * @param   none
 * @return  none
 */
void delay_init(void){}

/**
 * @brief   delay us
 * @param   nus: microseconds to delay
 * @return  none
 */
void delay_us(uint32_t nus)
{
	/* 使用简单的循环实现微秒级延时 */
	uint32_t i;
	for (i = 0; i < nus; i++)
	{
		__NOP(); __NOP(); __NOP(); __NOP(); __NOP();
		__NOP(); __NOP(); __NOP(); __NOP(); __NOP();
	}
}

/**
 * @brief   delay ms
 * @param   nms: milliseconds to delay
 * @return  none
 */
void delay_ms(uint32_t nms)
{
	/* 使用HAL库的毫秒级延时函数 */
	HAL_Delay(nms);
}

/**
 * @brief   delay s
 * @param   ns: seconds to delay
 * @return  none
 */
void delay_s(uint32_t ns)
{
	/* 使用HAL库的秒级延时函数 */
	while (ns--)
	{
		delay_ms(1000);
	}
}

/**
 * @brief   SPI select wizchip
 * @param   none
 * @return  none
 */
void wizchip_select(void)
{
    HAL_GPIO_WritePin(WIZ_SCS_PORT, WIZ_SCS_PIN, GPIO_PIN_RESET);
}

/**
 * @brief   SPI deselect wizchip
 * @param   none
 * @return  none
 */
void wizchip_deselect(void)
{
    HAL_GPIO_WritePin(WIZ_SCS_PORT, WIZ_SCS_PIN, GPIO_PIN_SET);
}

/**
 * @brief   SPI write 1 byte to wizchip
 * @param   dat:1 byte data
 * @return  none
 */
void wizchip_write_byte(uint8_t dat)
{
    HAL_SPI_Transmit(&hspi2, &dat, 1, HAL_MAX_DELAY);
}

/**
 * @brief   SPI read 1 byte from wizchip
 * @param   none
 * @return  1 byte data
 */
uint8_t wizchip_read_byte(void)
{
    uint8_t rx_data = 0;
    uint8_t tx_data = 0xFF; // Dummy data for reading
    HAL_SPI_TransmitReceive(&hspi2, &tx_data, &rx_data, 1, HAL_MAX_DELAY);
    return rx_data;
}

/**
 * @brief   SPI write buff from wizchip
 * @param   buff:write buff
 * @param   len:write len
 * @return  none
 */
void wizchip_write_buff(uint8_t *buf, uint16_t len)
{
    HAL_SPI_Transmit(&hspi2, buf, len, HAL_MAX_DELAY);
}

/**
 * @brief   SPI read buff from wizchip
 * @param   buff:read buff
 * @param   len:read len
 * @return  none
 */
void wizchip_read_buff(uint8_t *buf, uint16_t len)
{
    uint8_t tx_data = 0xFF; // Dummy data for reading
    HAL_SPI_TransmitReceive(&hspi2, &tx_data, buf, len, HAL_MAX_DELAY);
}

/**
 * @brief   hardware reset wizchip
 * @param   none
 * @return  none
 */
void wizchip_reset(void)
{
    HAL_GPIO_WritePin(WIZ_RST_PORT, WIZ_RST_PIN, GPIO_PIN_SET);
    HAL_Delay(10);
    HAL_GPIO_WritePin(WIZ_RST_PORT, WIZ_RST_PIN, GPIO_PIN_RESET);
    HAL_Delay(10);
    HAL_GPIO_WritePin(WIZ_RST_PORT, WIZ_RST_PIN, GPIO_PIN_SET);
    HAL_Delay(10);
}

/**
 * @brief   wizchip spi callback register
 * @param   none
 * @return  none
 */
void wizchip_spi_cb_reg(void)
{
    reg_wizchip_cs_cbfunc(wizchip_select, wizchip_deselect);
    reg_wizchip_spi_cbfunc(wizchip_read_byte, wizchip_write_byte);
    reg_wizchip_spiburst_cbfunc(wizchip_read_buff, wizchip_write_buff);
}

/**
 * @brief   Hardware Platform Timer Interrupt Callback Function
 * @note    This function is called when TIM2 period elapsed interrupt occurs
 */
//前函数放置在et_timer文件中。

//void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
//{
//	static uint32_t wiz_timer_1ms_count = 0;
//	
//	/* Check if the interrupt source is TIM2 */
//	if (htim->Instance == TIM2)
//	{
//		wiz_timer_1ms_count++;
//		if (wiz_timer_1ms_count >= 1000)
//		{
//			DHCP_time_handler();
//			wiz_timer_1ms_count = 0;
//		}
//	}
//}
