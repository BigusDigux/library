#include "MPU.h"

I2C_HandleTypeDef *MPU_hi2c;
#define Add 0x68 << 1

static int16_t ax = 0, ay = 0, az = 0, gx = 0, gy = 0, gz = 0;
static float GyroX = 0, GyroY = 0, GyroZ = 0, AccelX = 0, AccelY = 0, AccelZ = 0;
static float OffsetX = 0, OffsetY = 0, OffsetZ = 0;
static float dt = 0, lastTime = 0;

void MPU_Init(void){

	uint8_t checkByte;
	uint8_t data = 0x01;
	HAL_I2C_Mem_Read(MPU_hi2c, Add, 0x75, 1, &checkByte, 1, 500);
	if (checkByte == 0x68){
		HAL_I2C_Mem_Write(MPU_hi2c, Add, 0x6B, 1, &data, 1, 500);
		data = 0x00;
		HAL_I2C_Mem_Write(MPU_hi2c, Add, 0x19, 1, &data, 1, 500);
		HAL_I2C_Mem_Write(MPU_hi2c, Add, 0x1B, 1, &data, 1, 500);
		HAL_I2C_Mem_Write(MPU_hi2c, Add, 0x1C, 1, &data, 1, 500);
	}
}

static void MPU_ReadGyro(void){
	uint8_t data[6];
	HAL_I2C_Mem_Read(MPU_hi2c, Add, 0x43, 1, data, 6, 1000);
	gx = (int16_t)(data[0] << 8 | data[1]);
	gy = (int16_t)(data[2] << 8 | data[3]);
	gz = (int16_t)(data[4] << 8 | data[5]);
}

static void MPU_ReadAccel(void){
	uint8_t data[6];
	HAL_I2C_Mem_Read(MPU_hi2c, Add, 0x3B, 1, data, 6, 1000);
	ax = (int16_t)(data[0] << 8 | data[1]);
	ay = (int16_t)(data[2] << 8 | data[3]);
	az = (int16_t)(data[4] << 8 | data[5]);

}

void MPU_Offset(void){
	float sumGx = 0, sumGy = 0, sumGz = 0;
	for (uint16_t i = 0; i <= 500; i++){
		MPU_ReadGyro();
		sumGx += gx/131.0f;
		sumGy += gy/131.0f;
		sumGz += gz/131.0f;
		HAL_Delay(2);
	}
	OffsetX = sumGx/500.0f;
	OffsetY = sumGy/500.0f;
	OffsetZ = sumGz/500.0f;
}

static void MPU_Gyro(void){

	MPU_ReadGyro();
	dt = (HAL_GetTick() - lastTime)/1000.0f;
	lastTime = HAL_GetTick();
	GyroX = GyroX + (gx/131.0f - OffsetX)*10000/1000000.0f;
	GyroY = GyroY + (gy/131.0f - OffsetY)*10000/1000000.0f;
	GyroZ = GyroZ + (gz/131.0f - OffsetZ)*dt;
}

static void MPU_Accel(void){
	MPU_ReadAccel();
	AccelX = ax/16384.0f;
	AccelY = ay/16384.0f;
	AccelZ = az/16384.0f;
}

static void Pitch_Roll_Yaw(void){
	MPU_Accel();
	MPU_Gyro();
	GyroX = 0.97*GyroX + ((1 - 0.97)*atan(AccelX / (sqrt(AccelY*AccelY + AccelZ*AccelZ))))*(180/3.14159);
	GyroY = 0.97*GyroY + ((1-0.97)*atan(-AccelY/AccelZ))*(180/3.14159);
	if (GyroZ > 180.0f){
	    GyroZ -= 360.0f;
	}else if (GyroZ < -180.0f)
	    GyroZ += 360.0f;
}

int8_t MPU_Pitch(void){
	Pitch_Roll_Yaw();
	return (int8_t)GyroX;
}

int8_t MPU_Roll(void){
	Pitch_Roll_Yaw();
	return (int8_t)GyroY;
}

int8_t MPU_Yaw(void){
	Pitch_Roll_Yaw();
	return (int8_t)GyroZ;
}
