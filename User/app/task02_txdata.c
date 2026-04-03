#include "config.h"
#include "delay.h"


/*任务逻辑，本任务只向从机发送数据设定温度及开关*/


static tmr_t tmr_start_task02_txdata;
static void task02_txdata(int timer_id, void *data);
static uint8_t calculateXOR(const uint8_t *data);




//将任务加入队列
void start_task02_txdata(void)
{
	start_rpt_tmr(&tmr_start_task02_txdata,task02_txdata, MS_TO_TICKS(50));
}

static void task02_txdata(int timer_id,void *data)
{
	static uint8_t id = 1;
	static uint32_t task_run_num = 0;	
	uint8_t tx_data[16] ={0};
	
	
	//检测发送数据是否有回应，如果一个循环周期后还是为1则认为未收到数据，报警，
	//此数据在接收端根据从机反馈的数据进行置零
	if(tx_check[id] == 1)
	{
		//报警灯亮
	}	
	
	tx_data[0] = 0x7B;
	tx_data[1] = 0x7B;
	tx_data[2] = 0x09;//数量
	tx_data[3] = id;//地址
	tx_data[4] = 0x06;//读写
	tx_data[5] = 0x01;//寄存器地址
	tx_data[6] = slave_tx_data[id][0];//寄存器地址
	tx_data[7] = slave_tx_data[id][1];;//寄存器地址
	tx_data[8] = 0x00;//寄存器地址
	tx_data[9] = 0x00;//寄存器地址
	tx_data[10] = calculateXOR(tx_data);//校验
	tx_data[11] = 0x7D;
	tx_data[12] = 0x7D;
	
	for(uint8_t i = 0; i< 13;i++)
	{
		SendChar_slave(tx_data[i]);
	}
	
	tx_check[id]++;//发送成功记录为1，接受任务接到后减1
//地址轮询
	if(++id == SLAVE_NUM)
	{
		id = 1;
		if(task_run_num++ > 5)
		{//发送任务执行5次后，进行判断累计发送数量
			online_num = 0;
			for(uint8_t id_num = 1;id_num <SLAVE_NUM;id_num++)
			{
				if(tx_check[id_num] < 2)
				{
					online_num++;
				}
				
				if(tx_check[id_num] > 2)//大于2说明发送了两次数据没有返回数据，说明从机不在线
				{
					for(uint8_t s = 0;s < 32;s++ )
					{
						slave_rx_data[id_num][s] = 0;
					}
					tx_check[id_num] = 3;
				}
			}
			task_run_num = 0;
		}
	}
}

static uint8_t calculateXOR(const uint8_t *data)
{

    // 从第3字节开始计算8个字节的异或值 (跳过前两个0x7B)
    uint8_t xorValue = 0;
    for (uint8_t pos = 2; pos <= data[2]; pos++) {
        xorValue ^= data[pos];
    }
    return xorValue;
}






