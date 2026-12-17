#ifndef SPI_H
#define SPI_H

#define SPCR (*(volatile unsigned char *) 0x2C)
#define SPE 6
#define MSTR 4
#define SPR1 1
#define SPR0 0
#define SPSR (*(volatile unsigned char *) 0x2D)
#define SPIF 7
#define SPI2X 0
#define SPDR (*(volatile unsigned char *) 0x2E)
#define SPI_MOSI_PIN 3
#define SPI_MISO_PIN 4
#define SPI_SCK_PIN 5
#define SPI_DDRB_PORT_B (*(volatile unsigned char *) 0x04)


#endif 
