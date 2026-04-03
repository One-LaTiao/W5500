#include "fm24cl04.h"

#define SPEED_ADDR 0x0002
#define CURRENT_ADDR 0x0004

/*速度写入*/
void speed_write(uint8_t data)
{
	uint8_t buf[3] ={0x00,0x02};
	buf[2] = data;
	HAL_I2C_Master_Transmit(&hi2c1,FM24CL16_Write_1,buf,3,1000);
	HAL_Delay(2);
}

/*速度读出*/
void speed_read(uint8_t *data)
{
	uint8_t buf[3] ={0x00,0x02};
	HAL_I2C_Master_Transmit(&hi2c1,FM24CL16_Write_1,buf,2,1000);
	HAL_Delay(2);
	HAL_I2C_Master_Receive(&hi2c1,FM24CL16_Write_1,data,1,1000);
	HAL_Delay(2);

}

/*电流写入*/
void current_write(uint8_t data)
{
	uint8_t buf[3] ={0x00,0x04};
	
	buf[2] = data;
	HAL_I2C_Master_Transmit(&hi2c1,FM24CL16_Write_1,buf,3,1000);
	HAL_Delay(2);

}

/*电流读出*/
void current_read(uint8_t *data)
{
	uint8_t buf[3] ={0x00,0x04};
	HAL_I2C_Master_Transmit(&hi2c1,FM24CL16_Write_1,buf,2,1000);
	HAL_Delay(2);
	HAL_I2C_Master_Receive(&hi2c1,FM24CL16_Write_1,data,1,1000);
	HAL_Delay(2);
}


/*电机位置保存*/
void position_write(const uint8_t data)
{
	uint8_t buf[3] ={0x00,0x06};
	buf[2] = data;
	HAL_I2C_Master_Transmit(&hi2c1,FM24CL16_Write_1,buf,3,1000);
	HAL_Delay(2);
}

/*电机位置读出*/
void position_read(uint8_t *data)
{
	uint8_t buf[3] ={0x00,0x06};
	HAL_I2C_Master_Transmit(&hi2c1,FM24CL16_Write_1,buf,2,1000);
	HAL_Delay(2);
	HAL_I2C_Master_Receive(&hi2c1,FM24CL16_Write_1,data,1,1000);
	HAL_Delay(2);
}







