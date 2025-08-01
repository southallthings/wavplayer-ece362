/*
 * PlaySong.c
 *
 *  Created on: Apr 24, 2019
 *      Author: harri613
 */
#include "PlaySong.h"
#include "wavheader.h"
#include "DMATransfer.h"
#include "lcd_init.h"
#include "choice.h"
#include "playsong.h"

void playsong(){
	int choice = song_choice();
		Wavheader headStruct;
		headStruct = wavCreate(choice);

		char* fileName = NULL;
		switch(choice) {
		case 0:  fileName = "rebel.wav";
		break;
		case 1:  fileName = "rebel.wav";
		break;
				case 2:  fileName = "sine.wav";
				break;
				case 3:	 fileName = "allstar.wav";
				break;
				case 4:  fileName = "africa.wav";
				break;
				case 5:  fileName = "loztheme.wav";
				break;
				}


		DMA_DAC(headStruct.subchunk2Size, headStruct.sampleRate, fileName);
}
