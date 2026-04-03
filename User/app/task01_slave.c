#include "config.h"


/*协议收发任务*/
static tmr_t tmr_start_task01_slave;
static void task01_slave(int timer_id, void *data);/*协议处理*/


//添加任务队列中
void start_task01_slave(void)
{
	start_rpt_tmr(&tmr_start_task01_slave, task01_slave, MS_TO_TICKS(100));
}






/*协议处理*/
void task01_slave(int timer_id, void *data)
{
//	if(task_sta){

}
