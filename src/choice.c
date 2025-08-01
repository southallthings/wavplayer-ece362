/*
 * choice.c
 *
 *  Created on: Apr 22, 2019
 *      Author: oweng
 */


/*
 * song list
 *
 * rebel.wav
 * sine.wav
 * loztheme.wav
 * imperial.wav
 */
#include "choice.h"
#include "lcd_init.h"
#include "spi_sd.h"

int played = GPIO_IDR_4;
int up = GPIO_IDR_5;
int down = GPIO_IDR_3;
int max = 5;
int song_choice()
{
	int fileNumber=0;
	updateDisplay(fileNumber);
	display1("Welcome");
	display2("Choose song");

	while(1) {

		if((GPIOB->IDR & played) != played) {

			return fileNumber;
		}
		else if((GPIOB->IDR & up) != up){
			if(fileNumber!=1){
				fileNumber--;;
			}
			updateDisplay(fileNumber);
			nano_wait(500000000);
		}
		else if((GPIOB->IDR & down) != down){
			if(fileNumber!=max){
				fileNumber++;

			}
			updateDisplay(fileNumber);
			nano_wait(500000000);
		}

	}
}
	void updateDisplay(int fileNumber){
		display2("press play");
		switch(fileNumber) {
		case 1:  display1("rebel.wav");
		break;
		case 2:  display1("sine.wav");
		break;
		case 3:  display1("allstar.wav");
		break;
		case 4:  display1("africa.wav");
		break;
		case 5:  display1("zelda.wav");
		break;
		}
	}

