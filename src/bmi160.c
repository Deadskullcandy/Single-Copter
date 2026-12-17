#include "config.h"
#define CS_PIN 2

_Bool InitializeBMI160(){

    DDRB |= (1 << DDB2);
    SPI_MasterInit(); // Set up arudino for SPI
    PORTB |= (1 << CS_PIN); // Turn on CS
    SPI_MasterRecive(0x7F); // Dummy read
    PORTB &= ~(1 << CS_PIN);

    PORTB |= (1 << CS_PIN);
    if(SPI_MasterRecive(0x00) != 0xD1){ // Check ID
        return 0;
    }
    PORTB &= ~(1 << CS_PIN);

    PORTB |= (1 << CS_PIN); // Accesing PMU for accel normal mode
    SPI_MasterTransmit(0x7E, 0x11);
    PORTB &= ~(1 << CS_PIN);

    ///DELAY 5ms;
    delay_ms(5);

    PORTB |= (1 << CS_PIN); // Accesing PMU for gyro normal mode
    SPI_MasterTransmit(0x7E, 0x15);
    PORTB &= ~(1 << CS_PIN);
    
    //DELAY 100ms;
    delay_ms(100);

    PORTB |= (1 << CS_PIN); // PMU status verificaiton
    if(SPI_MasterRecive(0x03) != 0x14){
        return 0;
    }
    PORTB &= ~(1 << CS_PIN);

    PORTB |= (1 << CS_PIN); // Accel ODR range, undersampling off, Normal bandwidth
    SPI_MasterTransmit(0x40, 0x29); //200HZ
    PORTB &= ~(1 << CS_PIN);

    PORTB |= (1 << CS_PIN); // Accel measurement range
    SPI_MasterTransmit(0x41, 0x08);
    PORTB &= ~(1 << CS_PIN);
    
    PORTB |= (1 << CS_PIN); // Gyro measurement range
    SPI_MasterTransmit(0x42, 0x29); //1000degress/sec
    PORTB &= ~(1 << CS_PIN);

    PORTB |= (1 << CS_PIN); // Gyro range
    SPI_MasterTransmit(0x43, 0x01);
    PORTB &= ~(1 << CS_PIN);

    SPI_MasterRecive(0x7F); // Dummy read
    return 1;

}

unsigned char BMI160_read(unsigned char _register){
    PORTB |= (1 << CS_PIN);
    SPI_MasterRecive(_register);
    PORTB &= ~(1 << CS_PIN);
}

void BMI160_write(unsigned char _register, unsigned char _Data){
    PORTB |= (1 << CS_PIN);
    SPI_MasterTransmit(_register, _Data);
    PORTB &= ~(1 << CS_PIN);
}

void BMI160_burst_read(){
    PORTB |= (1 << CS_PIN);
    imu.Gyro_x = SPI_MasterRecive(0x0C);
    imu.Gyro_x |= (unsigned short) SPI_MasterRecive_Dummyread(0x00) << 8;
    imu.Gyro_y = SPI_MasterRecive_Dummyread(0x00);
    imu.Gyro_y |= (unsigned short) SPI_MasterRecive_Dummyread(0x00) << 8;
    imu.Gyro_z = SPI_MasterRecive_Dummyread(0x00);
    imu.Gyro_z |= (unsigned short) SPI_MasterRecive_Dummyread(0x00) << 8;
    imu.Accel_x = SPI_MasterRecive_Dummyread(0x00);
    imu.Accel_x |= (unsigned short) SPI_MasterRecive_Dummyread(0x00) << 8;
    imu.Accel_y = SPI_MasterRecive_Dummyread(0x00);
    imu.Accel_y |= (unsigned short) SPI_MasterRecive_Dummyread(0x00) << 8;
    imu.Accel_z = SPI_MasterRecive_Dummyread(0x00);
    imu.Accel_z |= (unsigned short) SPI_MasterRecive_Dummyread(0x00) << 8;
    PORTB &= ~(1 << CS_PIN);
}