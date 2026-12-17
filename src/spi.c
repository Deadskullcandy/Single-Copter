#include "spi.h"


void SPI_MasterInit(void){
    SPI_DDRB_PORT_B |= (1 << SPI_MOSI_PIN) | (1 << SPI_SCK_PIN);
    SPCR |= (1 << SPE)|(1 << MSTR)|(1 << SPR1)|(1 << SPR0);
    SPSR |= (1 << SPI2X);
}

void SPI_MasterTransmit(unsigned char cValue){
    SPDR = cValue;
    while(!(SPSR & (1<<SPIF)));
}

void SPI_MasterTransmit(unsigned char cAddress, unsigned char cData){
    cAddress &= ~(1 << 7);
    SPI_MasterTransmit(cAddress);
    SPI_MasterTransmit(cData);
}

unsigned char SPI_MasterRecive_Dummyread(){
    SPI_MasterTransmit(0x00);
    return SPDR;
}

char SPI_MasterRecive(unsigned char cAddress){
    cAddress |= (1 << 7);
    SPI_MasterTransmit(cAddress);
    SPI_MasterTransmit(0x00);
    return SPDR;
}
