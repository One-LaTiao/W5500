#include "config.h"
#include <stdio.h>
#include "wiz_platform.h"
#include "wizchip_conf.h"
#include "wiz_interface.h"
#include "loopback.h"



/*状态指示灯*/
static tmr_t tmr_start_led;
static void start_led(void);
volatile uint8_t bcd_value[11] = {0};





static int bsp_init(void)
{
	bsp_config();
//	STMFLASH_Read(Flash_Addr[0],flash_temp,44);
//	for(uint8_t i =0;i<SLAVE_NUM;i++)
//	{
//		slave_tx_data[i][0] =  flash_temp[i*2+1];
//		slave_tx_data[i][1] =  flash_temp[i*2+21];
//	}

	return 0;
}

static int app_init(void)
{
//    log_info("\r\nFirmware name: %s \r\n", FW_NAME);
//    log_info("version: %d.%d.%d \r\n", FW_VERSION_MAJOR, FW_VERSION_MINOR, FW_VERSION_patch);

	/*运行指示灯*/
	start_led();
	/*任务1处理*/	
//	start_task01_slave();
//	/*任务2运行*/
//	start_task02_txdata();
	/*任务3运行*/
	start_task03_err();
	/*任务4*/
//	start_task04_hmi();	
  return 0;
}

et_prod_init_func_t et_prod_init_tbl[] = {
    bsp_init,
    app_init,
    NULL,     /* !! NULL MUST be here as a sentinal  */
};

//看门狗
//static void tmr_iwdg_callback(int timer_id, void *data)
//{
//    HAL_IWDG_Refresh(&hiwdg);
//    start_tmr(&tmr_iwdg_handle, tmr_iwdg_callback, MS_TO_TICKS(400));
//}

/*状态指示灯处理*/
static void tmr_start_led_proc(int timer_id, void *data)
{

		HAL_GPIO_TogglePin(led1_GPIO_Port,led1_Pin);

	//编码器编号十位
	bcd_value[4] = !HAL_GPIO_ReadPin(bcd2_4_GPIO_Port,bcd2_4_Pin);
	bcd_value[3] = !HAL_GPIO_ReadPin(bcd2_3_GPIO_Port,bcd2_3_Pin);
	bcd_value[2] = !HAL_GPIO_ReadPin(bcd2_2_GPIO_Port,bcd2_2_Pin);
	bcd_value[1] = !HAL_GPIO_ReadPin(bcd2_1_GPIO_Port,bcd2_1_Pin);
	bcd_value[10] = bcd_value[4]<<3|bcd_value[3]<<2|bcd_value[2]<<1|bcd_value[1];
//编码器编号个位
	bcd_value[8] = !HAL_GPIO_ReadPin(bcd1_4_GPIO_Port,bcd1_4_Pin);
	bcd_value[7] = !HAL_GPIO_ReadPin(bcd1_3_GPIO_Port,bcd1_3_Pin);
	bcd_value[6] = !HAL_GPIO_ReadPin(bcd1_2_GPIO_Port,bcd1_2_Pin);
	bcd_value[5] = !HAL_GPIO_ReadPin(bcd1_1_GPIO_Port,bcd1_1_Pin);
	bcd_value[9] = bcd_value[8]<<3|bcd_value[7]<<2|bcd_value[6]<<1|bcd_value[5];
	bcd_value[0] = bcd_value[10] *10 + bcd_value[9];
	

}

static void start_led(void)
{
	start_rpt_tmr(&tmr_start_led, tmr_start_led_proc, MS_TO_TICKS(200));
}
