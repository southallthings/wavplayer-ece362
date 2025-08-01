/*
 * DMATransfer.h
 *
 *  Created on: Apr 20, 2019
 *      Author: oweng
 */

#ifndef DMATRANSFER_H_
#define DMATRANSFER_H_


#include "ff.h"
#include "waveParse.h"

uint16_t wavBuffer1[512];


void DMA_DAC(uint32_t DataSize, uint32_t SampleRate, char* fileName);

void config_DMA_DAC();
void config_TIM6(uint32_t rate);
void wave2Config();
void wave1Config();

void config_DMA_DAC();
void config_TIM6();
void DMA_PAUSE();
void DMA_PLAY();

#endif /* DMATRANSFER_H_ */
