#include "config.h"
#include "hmi_driver.h"
#include "cmd_process.h"
#include "hw_config.h"
#include "cmd_queue.h"




/*协议收发任务*/
static tmr_t tmr_start_task04_hmi;
static void task04_hmi(int timer_id, void *data);

//获取温度暂存变量
 uint8_t temp_value = 0;
 uint8_t switch_heat = 0;//0:关闭，1：打开

#define UI_TIM 100
uint16_t control_31 = 0;//文本控件31号
uint16_t control_32 = 0;//文本控件32号

uint16_t time_out = 0;
uint8  cmd_buffer[CMD_MAX_SIZE];                                                     //指令缓存



void UpdateUI(void);                                                                 //更新UI数据

void start_task04_hmi(void)
{
    start_rpt_tmr(&tmr_start_task04_hmi,task04_hmi, MS_TO_TICKS(5)); // 缩短采样周期
}

void task04_hmi(int timer_id, void *data)
{
	
	qsize  size = 0;       
	size = queue_find_cmd(cmd_buffer,CMD_MAX_SIZE);                              //从缓冲区中获取一条指令         
	if(size>0&&cmd_buffer[1]!=0x07)                                              //接收到指令 ，及判断是否为开机提示
	{                                                                           
			ProcessMessage((PCTRL_MSG)cmd_buffer, size);                             //指令处理  
	}                  
	

	
	if(time_out++ > 40)
	{
		UpdateUI();
		time_out = 0;
	}
}

/*! 
*  \brief  消息处理流程
*  \param msg 待处理消息
*  \param size 消息长度
*/
void ProcessMessage( PCTRL_MSG msg, uint16 size )
{
    uint8 cmd_type = msg->cmd_type;                                                  //指令类型
    uint8 ctrl_msg = msg->ctrl_msg;                                                  //消息的类型
    uint8 control_type = msg->control_type;                                          //控件类型
    uint16 screen_id = PTR2U16(&msg->screen_id);                                     //画面ID
    uint16 control_id = PTR2U16(&msg->control_id);                                   //控件ID
    uint32 value = PTR2U32(msg->param);                                              //数值


    switch(cmd_type)
    {  
    case NOTIFY_TOUCH_PRESS:                                                        //触摸屏按下
    case NOTIFY_TOUCH_RELEASE:                                                      //触摸屏松开
        NotifyTouchXY(cmd_buffer[1],PTR2U16(cmd_buffer+2),PTR2U16(cmd_buffer+4)); 
        break;                                                                    
    case NOTIFY_WRITE_FLASH_OK:                                                     //写FLASH成功
        NotifyWriteFlash(1);                                                      
        break;                                                                    
    case NOTIFY_WRITE_FLASH_FAILD:                                                  //写FLASH失败
        NotifyWriteFlash(0);                                                      
        break;                                                                    
    case NOTIFY_READ_FLASH_OK:                                                      //读取FLASH成功
        NotifyReadFlash(1,cmd_buffer+2,size-6);                                     //去除帧头帧尾
        break;                                                                    
    case NOTIFY_READ_FLASH_FAILD:                                                   //读取FLASH失败
        NotifyReadFlash(0,0,0);                                                   
        break;                                                                    
    case NOTIFY_READ_RTC:                                                           //读取RTC时间
        NotifyReadRTC(cmd_buffer[2],cmd_buffer[3],cmd_buffer[4],cmd_buffer[5],cmd_buffer[6],cmd_buffer[7],cmd_buffer[8]);
        break;
    case NOTIFY_CONTROL:
        {
            if(ctrl_msg==MSG_GET_CURRENT_SCREEN)                                    //画面ID变化通知
            {
                NotifyScreen(screen_id);                                            //画面切换调动的函数
            }
            else
            {
                switch(control_type)
                {
                case kCtrlButton:                                                   //按钮控件
                    NotifyButton(screen_id,control_id,msg->param[1]);                  
                    break;                                                             
                case kCtrlText:                                                     //文本控件
                    NotifyText(screen_id,control_id,msg->param);                       
                    break;                                                             
                case kCtrlProgress:                                                 //进度条控件
                    NotifyProgress(screen_id,control_id,value);                        
                    break;                                                             
                case kCtrlSlider:                                                   //滑动条控件
                    NotifySlider(screen_id,control_id,value);                          
                    break;                                                             
                case kCtrlMeter:                                                    //仪表控件
                    NotifyMeter(screen_id,control_id,value);                           
                    break;                                                             
                case kCtrlMenu:                                                     //菜单控件
                    NotifyMenu(screen_id,control_id,msg->param[0],msg->param[1]);      
                    break;                                                              
                case kCtrlSelector:                                                 //选择控件
                    NotifySelector(screen_id,control_id,msg->param[0]);                
                    break;                                                              
                case kCtrlRTC:                                                      //倒计时控件
                    NotifyTimer(screen_id,control_id);
                    break;
                default:
                    break;
                }
            } 
            break;  
        } 
    case NOTIFY_HandShake:                                                          //握手通知                                                     
        NOTIFYHandShake();
        break;
    default:
        break;
    }
}
/*! 
*  \brief  握手通知
*/
void NOTIFYHandShake(void)
{
   SetButtonValue(3,2,1);
}

/*! 
*  \brief  画面切换通知
*  \details  当前画面改变时(或调用GetScreen)，执行此函数
*  \param screen_id 当前画面ID
*/
void NotifyScreen(uint16 screen_id)
{
    //TODO: 添加用户代码


}

/*! 
*  \brief  触摸坐标事件响应
*  \param press 1按下触摸屏，3松开触摸屏
*  \param x x坐标
*  \param y y坐标
*/
void NotifyTouchXY(uint8 press,uint16 x,uint16 y)
{ 
    //TODO: 添加用户代码
}

/*! 
*  \brief  更新数据
*  注意：若串口屏没有RTC 请先看下工程画面ID，对应工功能画面的编号与下面数据刷新的一致
*/ 
void UpdateUI()
{
	//地址更新
	SetTextInt32(0,30,(uint32)slave_index,0,2);

	//温度
	if(control_31 == 0)
	{// 地址0  读写1  寄存器2  数据3
		SetTextInt32(0,31,(uint32)slave_rx_data[slave_index][12],1,2);//设定温度
	}
	else
	{
		control_31--;
		SetTextInt32(0,31,(uint32)temp_value,0,2);//实时温度
	}
	//开关
	if(control_32 == 0)
	{
		SetTextInt32(0,32,(uint32)slave_rx_data[slave_index][15],0,2);//实时开关状态
	}
	else
	{
		control_32--;
		SetTextInt32(0,32,(uint32)switch_heat,0,2);//实时开关状态
	}
	
	//当前控制状态，1为屏幕，0为拨码开关
//	SetTextInt32(0,33,(uint32)slave_rx_data[slave_index][14],0,2);
	if(slave_rx_data[slave_index][14])
	{
		SetTextValue(0,33,(uchar*)("屏幕"));
	}
	else
	{
		SetTextValue(0,33,(uchar*)("拨码"));
	}
	
	
	//在线状态
	if(tx_check[slave_index] < 2)
	{
//		SetTextInt32(0,34,(uint32)0,0,2);
		SetTextValue(0,34,(uchar*)("在线"));
	}
	else
	{
//		SetTextInt32(0,34,(uint32)1,0,2);
		SetTextValue(0,34,(uchar*)("离线"));
	}	
	//环境温度
	SetTextInt32(0,35,(uint32)slave_rx_data[slave_index][13],0,2);
	//座椅数量
	SetTextInt32(0,36,(uint32)online_num,0,2);
	//座椅温度
	for(uint8_t i =0;i<12;i++)
	{
		SetTextInt32(0,i+40,(uint32)slave_rx_data[slave_index][i],0,2);//实时温度
	}
	
	
	
}


/*! 
*  \brief  按钮控件通知
*  \details  当按钮状态改变(或调用GetControlValue)时，执行此函数
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param state 按钮状态：0弹起，1按下
*/
void NotifyButton(uint16 screen_id, uint16 control_id, uint8  state)
{
	switch(screen_id)
	{
		case 0: 
			switch(control_id)
			{
				case 2: //单个写入
					if(state)
					{
						if(temp_value == 0)
						{
							temp_value = slave_tx_data[slave_index][0];
						}
						if((switch_heat == 0) && slave_tx_data[slave_index][1]==switch_heat)
						{
							switch_heat = slave_tx_data[slave_index][1];
						}
						//保存到发送区
						slave_tx_data[slave_index][0] = temp_value;
						slave_tx_data[slave_index][1] = switch_heat;
						//保存到flash待存区
						flash_temp[slave_index*2+1] = temp_value;
						flash_temp[slave_index*2+21] = switch_heat;
						//保存到flash中
						STMFLASH_Write(Flash_Addr[slave_index],&flash_temp[slave_index*2],2);
						HAL_Delay(200);
						STMFLASH_Write(Flash_Addr[slave_index+10],&flash_temp[slave_index*2+20],2);
						HAL_Delay(200);
						
						control_31 = 0;
						control_32 = 0;
					}
					break;
				case 3: //切换座椅地址加
					if(state)
					{
						if(++slave_index == SLAVE_NUM)
						{
							slave_index = 01;
						}
						control_31 = 0;
						control_32 = 0;
					}
					break;
				case 4: //全部写入
					if(state)
					{
						for(uint8_t i = 0;i<SLAVE_NUM;i++)
						{
							slave_tx_data[i][0] = temp_value;
							slave_tx_data[i][1] = switch_heat; 
							flash_temp[i*2+1] = temp_value;
							flash_temp[i*2+21] = switch_heat;
						}
						STMFLASH_Write(Flash_Addr[0],flash_temp,44);
						HAL_Delay(200);
						STMFLASH_Read(Flash_Addr[0],flash_temp,44);
						for(uint8_t i =0;i<SLAVE_NUM;i++)
						{
							slave_tx_data[i][0] =  flash_temp[i*2+1];
							slave_tx_data[i][1] =  flash_temp[i*2+21];
						}						
						control_31 = 0;
						control_32 = 0;
					}
					break;
				case 5://切换座椅地址加
					if(state)
					{
						if(--slave_index == 0)
						{
							slave_index = 10;
						}
						control_31 = 0;
						control_32 = 0;
					}
					break;
				default:
					break;
			}
			break;
		
		default:
			break;
	}
}

/*! 
*  \brief  文本控件通知
*  \details  当文本通过键盘更新(或调用GetControlValue)时，执行此函数
*  \details  文本控件的内容以字符串形式下发到MCU，如果文本控件内容是浮点值，
*  \details  则需要在此函数中将下发字符串重新转回浮点值。
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param str 文本控件内容
*/
void NotifyText(uint16 screen_id, uint16 control_id, uint8 *str)
{
   float value=0;                                                            
   sscanf((const char*)str,"%f",&value);	
	switch(screen_id)
	{
		case 0:
			switch(control_id)
			{
				case 30: //座椅地址
					
					break;
				case 31: //设定温度
					if((uint8_t)value <= 50)
						temp_value = (uint16_t)value;
					if((uint8_t)value > 50)
						temp_value = 50;
						
					control_31 = UI_TIM;

					break;
				case 32: //设定开关
						switch_heat = (uint16_t)value;
						control_32 = UI_TIM;

					break;
				case 33: //当前状态
					
					break;
				case 34: //座椅数量

					break;
			}
			break;
		default:
			break;
		
	}
}                                                                                

/*!                                                                              
*  \brief  进度条控件通知                                                       
*  \details  调用GetControlValue时，执行此函数                                  
*  \param screen_id 画面ID                                                      
*  \param control_id 控件ID                                                     
*  \param value 值                                                              
*/                                                                              
void NotifyProgress(uint16 screen_id, uint16 control_id, uint32 value)           
{  
  
}                                                                                

/*!                                                                              
*  \brief  滑动条控件通知                                                       
*  \details  当滑动条改变(或调用GetControlValue)时，执行此函数                  
*  \param screen_id 画面ID                                                      
*  \param control_id 控件ID                                                     
*  \param value 值                                                              
*/                                                                              
void NotifySlider(uint16 screen_id, uint16 control_id, uint32 value)             
{                                                             

}

/*! 
*  \brief  仪表控件通知
*  \details  调用GetControlValue时，执行此函数
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param value 值
*/
void NotifyMeter(uint16 screen_id, uint16 control_id, uint32 value)
{
    //TODO: 添加用户代码
}

/*! 
*  \brief  菜单控件通知
*  \details  当菜单项按下或松开时，执行此函数
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param item 菜单项索引
*  \param state 按钮状态：0松开，1按下
*/
void NotifyMenu(uint16 screen_id, uint16 control_id, uint8 item, uint8 state)
{
    //TODO: 添加用户代码
}

/*! 
*  \brief  选择控件通知
*  \details  当选择控件变化时，执行此函数
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param item 当前选项
*/
void NotifySelector(uint16 screen_id, uint16 control_id, uint8  item)
{


}

/*! 
*  \brief  定时器超时通知处理
*  \param screen_id 画面ID
*  \param control_id 控件ID
*/
void NotifyTimer(uint16 screen_id, uint16 control_id)
{

}

/*! 
*  \brief  读取用户FLASH状态返回
*  \param status 0失败，1成功
*  \param _data 返回数据
*  \param length 数据长度
*/
void NotifyReadFlash(uint8 status,uint8 *_data,uint16 length)
{
    //TODO: 添加用户代码
}

/*! 
*  \brief  写用户FLASH状态返回
*  \param status 0失败，1成功
*/
void NotifyWriteFlash(uint8 status)
{
    //TODO: 添加用户代码
}

/*! 
*  \brief  读取RTC时间，注意返回的是BCD码
*  \param year 年（BCD）
*  \param month 月（BCD）
*  \param week 星期（BCD）
*  \param day 日（BCD）
*  \param hour 时（BCD）
*  \param minute 分（BCD）
*  \param second 秒（BCD）
*/
void NotifyReadRTC(uint8 year,uint8 month,uint8 week,uint8 day,uint8 hour,uint8 minute,uint8 second)
{

}




