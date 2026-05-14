#include "MPU6050_Reg.h"
#include "main.h"
#include "I2C.h"
#define MPU6050_ADDRESS		0xD0		//MPU6050的I2C从机地址

/**
  * 函    数：MPU6050等待事件
  * 参    数：同I2C_CheckEvent
  * 返 回 值：无
  */


/**
  * 函    数：MPU6050写寄存器
  * 参    数：RegAddress 寄存器地址，范围：参考MPU6050手册的寄存器描述
  * 参    数：Data 要写入寄存器的数据，范围：0x00~0xFF
  * 返 回 值：无
  */


/**
  * 函    数：MPU6050读寄存器
  * 参    数：RegAddress 寄存器地址，范围：参考MPU6050手册的寄存器描述
  * 返 回 值：读取寄存器的数据，范围：0x00~0xFF
  */
uint8_t MPU6050_ReadReg(uint8_t RegAddress)
{
	uint8_t data;
	HAL_I2C_Mem_Read(&hi2c2, MPU6050_ADDRESS, RegAddress, 1, &data, 2, HAL_MAX_DELAY);
	return data;
	//return (int16_t)((data[0] << 8) | data[1]);
}

/**
  * 函    数：MPU6050初始化
  * 参    数：无
  * 返 回 值：无
  */
void MPU6050_Init(void)
{
	/*MPU6050寄存器初始化，需要对照MPU6050手册的寄存器描述配置，此处仅配置了部分重要的寄存器*/
			//电源管理寄存器1，取消睡眠模式，选择时钟源为X轴陀螺仪
			//电源管理寄存器2，保持默认值0，所有轴均不待机
			//采样率分频寄存器，配置采样率
			//配置寄存器，配置DLPF
			//陀螺仪配置寄存器，选择满量程为±2000°/s
			//加速度计配置寄存器，选择满量程为±16g

	uint8_t data[6] = {0x01, 0x00, 0x09, 0x06, 0x18, 0x18};
	//uint8_t data[6] = {0x01, 0x00, 0x07, 0x00, 0x18, 0x18};
	HAL_I2C_Mem_Write(&hi2c2, MPU6050_ADDRESS, MPU6050_PWR_MGMT_1, 1,	&data[0], 1, HAL_MAX_DELAY);
	HAL_I2C_Mem_Write(&hi2c2, MPU6050_ADDRESS, MPU6050_PWR_MGMT_2, 1, &data[1], 1, HAL_MAX_DELAY);
	HAL_I2C_Mem_Write(&hi2c2, MPU6050_ADDRESS, MPU6050_SMPLRT_DIV, 1, &data[2], 1, HAL_MAX_DELAY);
	HAL_I2C_Mem_Write(&hi2c2, MPU6050_ADDRESS, MPU6050_CONFIG, 1, &data[3], 1, HAL_MAX_DELAY);
	HAL_I2C_Mem_Write(&hi2c2, MPU6050_ADDRESS, MPU6050_GYRO_CONFIG, 1, &data[4], 1, HAL_MAX_DELAY);
	HAL_I2C_Mem_Write(&hi2c2, MPU6050_ADDRESS, MPU6050_ACCEL_CONFIG, 1, &data[5], 1, HAL_MAX_DELAY);
}


/**
  * 函    数：MPU6050获取ID号
  * 参    数：无
  * 返 回 值：MPU6050的ID号
  */
uint8_t MPU6050_GetID(void)
{
	uint8_t idcard;
	HAL_I2C_Mem_Read(&hi2c2,MPU6050_ADDRESS, MPU6050_WHO_AM_I, 1,	&idcard, 1, HAL_MAX_DELAY);
	return idcard;		//返回WHO_AM_I寄存器的值
}

/**
  * 函    数：MPU6050获取数据
  * 参    数：AccX AccY AccZ 加速度计X、Y、Z轴的数据，使用输出参数的形式返回，范围：-32768~32767
  * 参    数：GyroX GyroY GyroZ 陀螺仪X、Y、Z轴的数据，使用输出参数的形式返回，范围：-32768~32767
  * 返 回 值：无
  */
void MPU6050_GetData(int16_t *AccX, int16_t *AccY, int16_t *AccZ, 
						int16_t *GyroX, int16_t *GyroY, int16_t *GyroZ)
{
	uint8_t buf[14];
	// 一次性连续读取 14 字节（加速度+温度+陀螺仪）
	HAL_I2C_Mem_Read(&hi2c2, MPU6050_ADDRESS, MPU6050_ACCEL_XOUT_H, 1, buf, 14, HAL_MAX_DELAY);

	*AccX  = (int16_t)(buf[0]  << 8 | buf[1]);
	*AccY  = (int16_t)(buf[2]  << 8 | buf[3]);
	*AccZ  = (int16_t)(buf[4]  << 8 | buf[5]);
	*GyroX = (int16_t)(buf[8]  << 8 | buf[9]);
	*GyroY = (int16_t)(buf[10] << 8 | buf[11]);
	*GyroZ = (int16_t)(buf[12] << 8 | buf[13]);
					//数据拼接，通过输出参数返回
}
