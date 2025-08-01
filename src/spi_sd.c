/*
 * spi_sd.c
 *
 *  Created on: Apr 20, 2019
 *      Author: oweng
 */


/**
  ******************************************************************************
  * @file    main.c
  * @author  Ac6
  * @version V1.0
  * @date    01-December-2013
  * @brief   Default main function.
  ******************************************************************************
*/

#include "lcd_init.h"
#include "spi_sd.h"

//MOSI = PB15
//MISO = PB14
//SCK = PB13
//NSS = PB12

char SDCARD_CMD(char cmd, long arg) {
	char crc = 0xff;
	char status_;
	if(cmd == CMD0) {
		crc = 0x95;
	}
	else if (cmd == CMD8) {
		crc = 0x87;
	}

	comm(0xff);
	comm(cmd | 0x40);
	comm(arg>>24);
	comm(arg>>16);
	comm(arg>>8);
	comm(arg>>0);
	comm(crc);
	for (uint8_t i = 0; ((status_ = comm(0xff)) & 0XF0) && i != 0X08; i++)
	;

	return status_;
}

char SDCARD_ACMD(char cmd, long arg) {

//	char status;
	SDCARD_CMD(CMD55, 0x00000000);
	return SDCARD_CMD(cmd, arg);

}

char SDCARD_INIT() {
	BYTE res = 0;
	bitBang_Init();

	SPI_Initialize();
	//delay_ms(10);


	for (int i=0; i<10; i++){
		res=SDCARD_CMD(CMD0,0x00000000);

	}
	if (res==0x01){
	SDCARD_CMD(CMD8,0x000001AA);

	while(res != 0x00)
	{
		res = SDCARD_ACMD(CMD41,0x00000000);
	}

	}
	return res;
}

char sd_spi(){
	/*
	 * enable FF_FS_EXFAT IN
	 */


	//reset both spi channels
	SPI2 -> SR = 0x0002;
	SPI1 -> SR = 0x0002;

	char result = SDCARD_INIT();

	if (result != 0)
	{
		RCC -> AHBENR |= RCC_AHBENR_GPIOBEN;
		GPIOB -> MODER |= 1 << 2;
		GPIOB -> ODR |= 1 << 1;
	}

	f_mount(&FatFs, "", 0);		/* Give a work area to the default drive	*/
return result;


}


//************************************************************
//*(uint8_t *)&
char comm(char data)
{

	char res = 0;

	while ((SPI2->SR & SPI_SR_TXE) == 0); /* Test Tx empty */

	*(uint8_t *)& (SPI2->DR) = data; /* Will initiate 8-bit transmission if TXE */

	while (!((SPI2 -> SR) & (SPI_SR_RXNE)));

	res = *(uint8_t *)& (SPI2 -> DR);

	return res;

}

//************************************************************

void bitBang_Init()
{

	//set up MOSI, SCK, NSS as normal outputs
	RCC -> AHBENR |= RCC_AHBENR_GPIOBEN;
	GPIOB -> MODER |= (1 << (2 * 15)); //MOSI
	GPIOB -> MODER |= (1 << (2 * 13)); //SCK
	GPIOB -> MODER |= (1 << (2 * 12)); //NSS

	//Make SCK low
	GPIOB -> BSRR |= GPIO_BSRR_BR_13;

	//SET CS/MOSI high
	CS_MOSI_HIGH();

	int toggle = 0;

	//toggle 150 cycles SCLK/int i = 0; i < 150; i ++
	for(int i = 0; i < 150; i ++)
	{

		nano_wait(250);

		if (toggle == 0)
		{
			//set sclk high
			GPIOB -> BSRR |= GPIO_BSRR_BS_13;
			toggle = 1;
		}

		else
		{
			//set sclk low
			toggle = 0;
			GPIOB -> BSRR |= GPIO_BSRR_BR_13;
		}

	}

	CS_Low();

	//set cs and mosi low
}

//************************************************************

void SPI_Initialize()
{

	//enable GPIO Ports
	RCC -> AHBENR |= RCC_AHBENR_GPIOBEN;
	//enable SPI clock
	RCC -> APB1ENR |= RCC_APB1ENR_SPI2EN;

	//alternate function
	GPIOB -> MODER &= ~((3 << 15 * 2) | (3 << 14 * 2) | (3 << 13 * 2));
	GPIOB -> MODER |= (2 << 15 * 2) | (2 << 14 * 2) | (2 << 13 * 2);

	//AF for CS
	GPIOB -> MODER &= ~((3 << 12 * 2));
	GPIOB -> MODER |= (2 << 12 * 2);
	GPIOB -> AFR[1] &= (0xF << (4 * 4));

	//set to correct alternate function
	GPIOB -> AFR[1] &= ~((0xF << (7 * 4)) | (0xF << (6 * 4)) | (0xF << (5 * 4)) );

	//SPI SETUP
	SPI2 -> CR1 &= ~SPI_CR1_SPE; //disable

	//FULL DUPLEX
	SPI2 -> CR1 &= ~SPI_CR1_BIDIMODE; //full-duplex
	SPI2 -> CR1 |= SPI_CR1_MSTR;//master mode
	SPI2 -> CR2 |= SPI_CR2_DS_0 | SPI_CR2_DS_1 | SPI_CR2_DS_2; //8-bit data size
	SPI2 -> CR1 &= ~(SPI_CR1_CPOL | SPI_CR1_CPHA); //CK 0 when idle/2nd transition data capture edge
	SPI2 -> CR1 |=  SPI_CR1_BR_0 | SPI_CR1_BR_1 | SPI_CR1_BR_2; //baud rate psc = 16
	SPI2 -> CR1 &= ~(SPI_CR1_LSBFIRST); //MSB first
	SPI2 -> CR2 |= SPI_CR2_NSSP | SPI_CR2_SSOE;

	SPI2 -> CR2 |= SPI_CR2_FRXTH;


	SPI2 -> CR1 |= SPI_CR1_SPE; //enable
}




//************************************************************

void CS_MOSI_HIGH()
{
	//set PB15 and PB12
	GPIOB->BSRR |= GPIO_BSRR_BS_12 | GPIO_BSRR_BS_15;
}

void CS_MOSI_LOW()
{
	//clear PB15 and PB12
	GPIOB->BSRR |= GPIO_BSRR_BR_12 | GPIO_BSRR_BR_15;
}

void CS_Low()
{
	GPIOB -> BSRR |= GPIO_BSRR_BR_12;
}

void CS_High()
{
	GPIOB -> BSRR |= GPIO_BSRR_BS_12;
}
//************************************************************

void nano_wait(unsigned int n) {
    asm(    "        mov r0,%0\n"
            "repeat: sub r0,#83\n"
            "        bgt repeat\n" : : "r"(n) : "r0", "cc");
}



