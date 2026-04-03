#include "bsp.h"

uint16_t ad_value[13] = {0};
uint8_t uart_hmi_data = 0;
uint8_t uart_data = 0;




/*向从机发送数据变量
总控向主控消息
1、帧头   0x7B 0x7B  	2字节
2、数量   0x09-0xFF    	1字节
3、ID      0x00-0xFF	1   （地址为FF时，为广播状态，从机不返回数据）
4、读写   0x09（设置写）0x06（控制写），0x03（读）	1 
5、寄存器地址  0-FF 	1
6、数据位
		1、总开总关
		2、温度设定
		3、0x00
		4、0x00
7、校验位    1
8、帧尾 7D 7D*/
uint8_t slave_tx_data[SLAVE_NUM][4]={0};//从机发送数据
uint8_t slave_index = 1;

/*从机数据显示
1、帧头   0x7B 0x7B  	2字节
2、数量   0x09-0xFF    	1字节
3、ID      0x00-0xFF	1   （地址为FF时，为广播状态，从机不返回数据）
4、读写   0x09（设置写）0x06（控制写），0x03（读）	1 
5、寄存器地址  0-FF 	1
6、数据位
		0、坐垫1温度
		1、靠背1温度
		2、坐垫2温度
		3、靠背2温度
		4、坐垫3温度
		5、靠背3温度
		6、坐垫4温度
		7、靠背4温度
		8、坐垫5温度
		9、靠背5温度
		10、坐垫6温度
		11、靠背6温度
		12、目标温度
		13、环境温度
		14、开关状态
		15、受控状态
7、校验位    1
8、帧尾 7D 7D*/

uint8_t slave_rx_data[SLAVE_NUM][32] = {0};



/*flash 数据*/
uint16_t flash_temp[64] = {0};//1-10的温度
uint32_t flash_data[32] = {0};


//发送数据记录
uint8_t tx_check[SLAVE_NUM]={0};
uint8_t online_num = 0;//在线数量


/*串口中断接收回调*/
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart == &huart1)
	{
		queue_push(uart_hmi_data);			
		HAL_UART_Receive_DMA(huart,&uart_hmi_data,1);
	}
//	if (huart == &huart2)
//	{
//		uart_queue_push(uart_data);			
//		HAL_UART_Receive_DMA(huart,&uart_data,1);
//	}
}



//串口屏使用
void SendChar(uint8_t t)
{
	HAL_UART_Transmit(&huart1,&t,1,10);
}

//从机使用
void SendChar_slave(uint8_t t)
{
//	HAL_UART_Transmit(&huart2,&t,1,10);
}



/*配置初始化*/
void bsp_config(void)
{
	HAL_UART_Receive_DMA(&huart1,&uart_hmi_data,1);
//	HAL_UART_Receive_DMA(&huart2,&uart_data,1);

}

