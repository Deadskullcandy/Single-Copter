#include "config.h"
#include "spi.h"


IMU_Data imu_bmi160;


void sei(void){
    __asm__ __volatile__ ("sei" ::: "memory");
}



int main(void)
{
    sei();
    InitializeBMI160();

    while (1)
    {
        
    }

    return 0;
}