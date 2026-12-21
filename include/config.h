#ifndef CONFIG_H
#define CONFIG_H

#define F_CPU 16000000UL



#define DDRB (*(volatile unsigned char *) 0x04)
#define DDB5 5
#define DDB4 4
#define DDB3 3
#define DDB2 2
#define PORTB (*(volatile unsigned char *) 0x05)
#define PORTB5 5
#define PORTB4 4
#define PORTB3 3
#define PORTB2 2


#define FOC_CONF (*(volatile unsigned char *) 0x69)
#define foc_gry_en 6
#define foc_acc_x 4
#define foc_acc_y 2
#define foc_acc_z 0

typedef struct {
    signed short Gyro_x;
    signed short Gyro_y;
    signed short Gyro_z;

    signed short Accel_x;
    signed short Accel_y;
    signed short Accel_z;

}IMU_Data;

extern IMU_Data imu_bmi160;
extern IMU_Data imu_mpu6050;




#endif
