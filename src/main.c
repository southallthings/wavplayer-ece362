/**
  ******************************************************************************
  * @file    main.c
  * @author  Ac6
  * @version V1.0
  * @date    01-December-2013
  * @brief   Default main function.
  ******************************************************************************
*/


/*
 * song list
 *
 * rebel.wav
 * sine.wav
 * loz.wav
 * imperial.wav
 * guitar.wav
 *
 */

#include "stm32f0xx.h"
#include "stm32f0_discovery.h"

#include "spi_sd.h"
#include "wavheader.h"
#include "DMATransfer.h"
#include "lcd_init.h"
#include "choice.h"
#include "playsong.h"

int main(void)
{
	spi_init_lcd();
	button_init();

	char res = sd_spi();

	if (res = 0x01){
		while(1){
	playsong();
		}

	}
}
