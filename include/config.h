#ifndef CONFIG_H
#define CONFIG_H

#define F_CPU 16000000UL


// Output and inputPorts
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

// Timer 
#define TCCR1A (*( volatile unsigned char *) 0x80) //Prescaller stuff
#define WGM11 1
#define WGM10 0
#define TCCR1B (*( volatile unsigned char *) 0x81) //Prescaller stuff
#define WGM13 4
#define WGM12 3
#define CS12 2 // timer mode
#define CS11 1
#define CS10 0
#define TCNT1L (*( volatile unsigned short *) 0x84) // Actually counter numbers
#define OCR1AL (*( volatile unsigned short *) 0x88) // Output compare value
#define TIMSK1 (*( volatile unsigned char *) 0x6F)  //Timer interupt enable 
#define OCIE1A 1
#define TIFR1 (*( volatile unsigned char *) 0x36)
#define OCF1A 1

// Global Interupts




// IMU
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
