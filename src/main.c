#include "config.h"
#include "spi.h"


IMU_Data imu_bmi160;
IMU_Data imu_mpu6050;

int main(void)
{

    while (1)
    {
        InitializeBMI160();
        
    }

    return 0;
}