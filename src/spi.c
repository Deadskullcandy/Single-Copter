#include "spi.h"


void SPI_MasterInit(void){
    SPI_DDRB_PORT_B |= (1 << SPI_MOSI_PIN) | (1 << SPI_SCK_PIN);
    SPCR |= (1 << SPE)|(1 << MSTR)|(1 << SPR1)|(1 << SPR0);
    SPSR |= (1 << SPI2X);
}

static void SPI_MasterTransmit(unsigned char cAddress){
    SPDR = cAddress;
    while(!(SPSR & (1<<SPIF)));
}

void SPI_MasterTransmit(unsigned char cAddress, unsigned char cData){
    SPI_MasterTransmit(cAddress);
    SPDR = cData;
    while(!(SPSR & (1<<SPIF)));
}


char SPI_MasterRecive(unsigned char cAddress){
    SPDR = cAddress;
    while(!(SPSR & (1<<SPIF)));
    return SPDR;
}
