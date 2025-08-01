/*
 * waveParse.c
 *
 *  Created on: Apr 20, 2019
 *      Author: oweng
 */

#include "waveParse.h"
#include "wavheader.h"
#include "ff.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>


struct Wavheader wavCreate(int choice)
{

	FIL waveFile;
	UINT br;

	FRESULT fr;

	Wavheader headStruct;

	if(choice == 1)
	{
		f_open(&waveFile, "rebel.wav", FA_READ);
	}
	else if ( choice == 2)
	{
		f_open(&waveFile, "sine.wav", FA_READ);
	}



	fr = f_read(&waveFile, &headStruct, 44, &br);						/* read size of header	*/

	fr = f_close(&waveFile);								/* Close the file	*/

	return headStruct;

}

