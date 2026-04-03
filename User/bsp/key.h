#ifndef __KEY_H__
#define __KEY_H__

#include "main.h"




extern uint8_t jog_call_keydata;







/* 按键ID, 主要用于bsp_KeyState()函数的入口参数 */
typedef enum {
/* K1 */ G_LED_OFF = 0,
/* K2 */ G_LED_ON,
/* K3 */ CALL_OFF,

} KEY_ID_E;




/*
    按键滤波时间50ms, 单位10ms。
    只有连续检测到50ms状态不变才认为有效，包括弹起和按下两种事件
    即使按键电路不做硬件滤波，该滤波机制也可以保证可靠地检测到按键事件
*/
#define KEY_FILTER_TIME   5
#define KEY_LONG_TIME     1           /* 单位10ms， 持续1秒，认为长按事件 */

/*
    每个按键对应1个全局的结构体变量。
*/
typedef struct {
    /* 下面是一个函数指针，指向判断按键手否按下的函数 */
    uint8_t (*IsKeyDownFunc)(void); /* 按键按下的判断函数,1表示按下 */
	
    uint8_t  Count;         /* 滤波器计数器 */
    uint16_t LongCount;     /* 长按计数器 */
    uint16_t LongTime;      /* 按键按下持续时间, 0表示不检测长按 */
    uint8_t  State;         /* 按键当前状态（按下还是弹起） */
    uint8_t  RepeatSpeed;   /* 连续按键周期 */
    uint8_t  RepeatCount;   /* 连续按键计数器 */
} KEY_T;

/*修改标记*/
/*
    定义键值代码, 必须按如下次序定时每个键的按下、弹起和长按事件

    推荐使用enum, 不用#define，原因：
    (1) 便于新增键值,方便调整顺序，使代码看起来舒服点
    (2) 编译器可帮我们避免键值重复。
*/
typedef enum {
	KEY_NONE = 0,           /* 0 表示按键事件 */
	
	PRESS_DOWN_LED_OFF,      //点动靠背上按下
	BOUNCE_LED_OFF,          //点动靠背上弹起
	LONG_PRESS_LED_OFF,      //点动靠长按

	PRESS_DOWN_LED_ON,       //点动靠背下按下
	BOUNCE_LED_ON,           //点动靠背下弹起
	LONG_PRESS_LED_ON,       //点动靠背下长按

	PRESS_DOWN_CALL,         //呼叫按下
	BOUNCE_CALL,             //呼叫弹起
	LONG_PRESS_CALL,         //呼叫长按
	
} KEY_ENUM;





/* 按键FIFO用到变量 */
#define KEY_FIFO_SIZE   10
typedef struct {
    uint8_t Buf[KEY_FIFO_SIZE];     /* 键值缓冲区 */
    uint8_t Read;                   /* 缓冲区读指针1 */
    uint8_t Write;                  /* 缓冲区写指针 */
    uint8_t Read2;                  /* 缓冲区读指针2 */
} KEY_FIFO_T;

/* 供外部调用的函数声明 */
void bsp_InitKey(void);
void bsp_KeyScan10ms(void);
void bsp_KeyScan1ms(void);

#endif

/***************************** 安富莱电子 www.armfly.com (END OF FILE) *********************************/


