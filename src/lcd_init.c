/*
 * lcd_init.c
 *
 *  Created on: Apr 21, 2019
 *      Author: harri613
 */

#include "lcd_init.h"
int buttonCount =0;
void spi_init_lcd(void) {

    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    GPIOA->MODER |= 2<<10;
    GPIOA->MODER |= 2<<14;
    GPIOA->MODER |= 2<<30;

	RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;

	SPI1->CR1 |= SPI_CR1_BIDIMODE | SPI_CR1_BIDIOE | SPI_CR1_MSTR | SPI_CR1_BR_0 | SPI_CR1_BR_1 | SPI_CR1_BR_2;
	SPI1->CR1 &= ~(SPI_CR1_CPOL | SPI_CR1_CPHA);
	SPI1->CR2 = SPI_CR2_NSSP | SPI_CR2_SSOE | SPI_CR2_DS_3 |SPI_CR2_DS_0;
	SPI1->CR1 |= SPI_CR1_SPE;
	lcd_startup();
//
//	display1("Press play");
//	display2("LiNE UP");

}

void spi_cmd(char b) {
    // Your code goes here.
	while((SPI1->SR & SPI_SR_TXE)==0);
	SPI1->DR = b;

}

void spi_data(char b) {
    // Your code goes here.
	while((SPI1->SR & SPI_SR_TXE)==0);
	SPI1->DR = 0x200 + b;

}

void display1(const char *s) {
    // put the cursor on the beginning of the first line (offset 0).
    spi_cmd(0x80 + 0);
    int x;
    for(x=0; x<16; x+=1)
        if (s[x])
            spi_data(s[x]);
        else
            break;
    for(   ; x<16; x+=1)
    	spi_data(' ');
}

//===========================================================================
// Display a string on line 2.
//===========================================================================
void display2(const char *s) {
    // put the cursor on the beginning of the second line (offset 64).
    spi_cmd(0x80 + 64);
    int x;
    for(x=0; x<16; x+=1)
        if (s[x] != '\0')
        	spi_data(s[x]);
        else
            break;
    for(   ; x<16; x+=1)
    	spi_data(' ');
}

void lcd_startup(void) {
    nano_wait(100000000); // Give it 100ms to initialize
    spi_cmd(0x38);  // 0011 NF00 N=1, F=0: two lines
    spi_cmd(0x0c);  // 0000 1DCB: display on, no cursor, no blink
    spi_cmd(0x01);  // clear entire display
    nano_wait(6200000); // clear takes 6.2ms to complete
    spi_cmd(0x02);  // put the cursor in the home position
    spi_cmd(0x06);  // 0000 01IS: set display to increment
}

void button_init() {
	RCC->AHBENR |= RCC_AHBENR_GPIOBEN;
GPIOB->MODER &=~( 3<<6 || 3<<8 ||3<<10);


	/*
	SYSCFG->EXTICR[0] |= SYSCFG_EXTICR1_EXTI0;
	SYSCFG->EXTICR[1] &= (uint16_t)~SYSCFG_EXTICR1_EXTI0_PA; //select port a for pin1 exti
	EXTI->IMR = 1;
	EXTI->RTSR = EXTI_RTSR_TR0;
	//EXTI->FTSR = 1;

	NVIC_EnableIRQ(EXTI0_1_IRQn);
	NVIC_SetPriority(EXTI0_1_IRQn,6);

}

void EXTI0_1_IRQHandler(void){
	EXTI->PR |= EXTI_PR_PR1;
	// buttonCount++;
	 if(buttonCount==0){
	display1("HI");
	 buttonCount++;

	 }
	 else if(buttonCount ==1){
		 display1("job");
		 buttonCount++;

	 }
	 else if(buttonCount==2){
		 buttonCount=0;
		 display1("0");
	 }
*/
}


