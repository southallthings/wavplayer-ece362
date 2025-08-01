/*
 * wavheader.h
 *
 *  Created on: Apr 18, 2019
 *      Author: harri613
 */

#ifndef WAVHEADER_H_
#define WAVHEADER_H_

#include "ff.h"


typedef struct Wavheader{
	char chunkID[4];
	uint32_t chunkSize;
	char format[4];
	char subchunkID[4];
	uint32_t subchunkSize;
	uint16_t audioFormat;
	uint16_t numChannels;
	uint32_t sampleRate;
	uint32_t byteRate;
	uint16_t blockAlign;
	uint16_t bitsperSample;
	char subchunkID2[4];
	uint32_t subchunk2Size;
} Wavheader;

#endif /* WAVHEADER_H_ */
