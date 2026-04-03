#include "config.h"
#include "wiz_platform.h"
#include "wizchip_conf.h"
#include "wiz_interface.h"
#include "loopback.h"
#include "key.h"




static tmr_t tmr_start_task01_data;//任务队列
static void task03_err(int timer_id, void *data);//任务函数



#define SOCKET_ID 0
#define ETHERNET_BUF_MAX_SIZE (1024 * 2)

static uint16_t task_time = 0;



/* network information */
wiz_NetInfo default_net_info = {
    .mac = {0x00, 0x08, 0xdc, 0x12, 0x22, 0x12},
    .ip = {192, 168, 81, 51},
    .gw = {192, 168, 81, 1},
    .sn = {255, 255, 255, 0},
    .dns = {8, 8, 8, 8},
    .dhcp = NETINFO_STATIC}; 

uint8_t ethernet_buf[ETHERNET_BUF_MAX_SIZE] = {0};
uint16_t local_port = 8004;


//添加任务队列中
void start_task03_err(void)
{
	/* wizchip init */
	wizchip_initialize();//芯片初始化
	network_init(ethernet_buf, &default_net_info);//设置网络信息，ip等
	/* Enable keepalive,Parameter 2 is the keep alive time, with a unit of 5 seconds */
	setSn_KPALVTR(SOCKET_ID, 6); // 30s keepalive 套接字访问
	
	start_rpt_tmr(&tmr_start_task01_data,task03_err, MS_TO_TICKS(1));
}

uint8_t data1[8] = {0x01,0x03,0x02,0x00,0x00,0x06};//无充电
uint8_t data2[8] = {0x01,0x03,0x02,0x00,0x01,0x07};//充电
uint16_t time_count = 0;
uint16_t light_count = 0;
uint8_t task_sta = 0;

/*电机执行*/
static void task03_err(int timer_id,void *data)
{
	if(task_time++ >10)
	{
		bsp_KeyScan10ms();
		task_time = 0;
	}
	

	if(time_count++ > 100)
	{
			
		if(task_sta){
							HAL_UART_Transmit(&huart1,data1,6,HAL_MAX_DELAY);

			if(light_count++ > 50)
			{
				task_sta = 1;
				light_count = 0;
			}
			
			
		}else{
				HAL_UART_Transmit(&huart1,data2,6,HAL_MAX_DELAY);

			if(light_count++ > 50)
			{
				task_sta = 0;
				light_count = 0;
			}
		}
		time_count = 0;

	}
	
	
	
	
	loopback_tcps(SOCKET_ID, ethernet_buf, local_port,bsp_GetKey());//tcp回环测试

}























