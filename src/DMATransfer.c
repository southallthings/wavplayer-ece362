/**
  ******************************************************************************
  * @file    main.c
  * @author  Ac6
  * @version V1.0
  * @date    01-December-2013
  * @brief   Default main function.
  ******************************************************************************
*/


#include "stm32f0xx.h"
#include "stm32f0_discovery.h"
#include "DMATransfer.h"
#include "ff.h"
#include "lcd_init.h"
#include "spi_sd.h"


FATFS FatFs;		/* FatFs work area needed for each volume */
FIL Fil;			/* File object needed for each open file */
DIR Dir;

uint16_t wavBuffer1[512]; // 2-byte array


FIL wavefile;
UINT br;

int play = 1;
int DataSize = 0;

void DMA_PLAY() {
	play=1;

}
void DMA_PAUSE() {
	play=0;
}

void DMA_DAC(uint32_t datalength, uint32_t SampleRate, char* fileName)
{
	display1(fileName);
	DataSize = datalength;

	RCC -> AHBENR |= RCC_AHBENR_GPIOAEN;
	RCC -> AHBENR |= RCC_AHBENR_DMA1EN; //enable DMA channel 1
	RCC -> APB1ENR |= RCC_APB1ENR_DACEN; //enable DAC
	RCC -> APB1ENR |= RCC_APB1ENR_TIM6EN; //enable tim6

	GPIOA -> MODER |= 3 << (2 * 4);

	config_DMA_DAC();
	config_TIM6(SampleRate);


	f_mount(&FatFs, "", 0);		/* Give a work area to the default drive	*/

//	f_open(&wavefile, "africa.wav", FA_READ);
	f_open(&wavefile, fileName, FA_READ);


	f_lseek(&wavefile, 44);
	f_read(&wavefile, wavBuffer1, 1024, &br);

			for(int i = 0; i < 512; i++)
			{
				wavBuffer1[i] += (32767);
				wavBuffer1[i] /= 16;
			}
	SPI2->CR1 &= ~(SPI_CR1_BR);
	SPI2->CR1 |= (SPI_CR1_BR_0);
	display2("Play");
	DMA1_Channel3 -> CCR |= DMA_CCR_EN;

	while(1)
	{
		if (DataSize <= 0 )
		{
			break;
		}

		if (!(GPIOB->IDR & GPIO_IDR_4))
		{
			DMA_PLAY();
			display2("Play");


			nano_wait(500000000);

			DMA1_Channel3 -> CCR |= DMA_CCR_EN;

		}

		while ((DataSize > 0) && (play == 1) )
		{
			datalength=DataSize;

			if (!(GPIOB->IDR & GPIO_IDR_4))
			{
				DMA_PAUSE();
				display2("Pause");
				DMA1_Channel3 -> CCR &= ~(DMA_CCR_EN); //disable channel 3
				nano_wait(500000000);

				break;
			}
			if (DataSize < 512)
					{
						DataSize = 0;
					}
		}
	}


	RCC -> APB1ENR &= ~RCC_APB1ENR_DACEN; //disable DAC
	RCC -> APB1ENR &= ~RCC_APB1ENR_TIM6EN; //disable tim6
	display1("END OF SONG");
	display2("");
	f_close(&wavefile);
	micro_wait(5000000);
//	playsong();
}





void DMA1_Channel2_3_IRQHandler(){


	if (DMA1 -> ISR & DMA_ISR_HTIF3) //if half transfer complete
	{

		DMA1 -> IFCR |= DMA_IFCR_CHTIF3; //clear half transmission complete flag

		f_read(&wavefile, wavBuffer1, 512, &br);

		for(int i = 0; i < 256; i++)
		{
			wavBuffer1[i] += 32767;
			wavBuffer1[i] /= 16;
		}

		DataSize -= 512;

		if (DataSize < 512)
		{
			DataSize = 0;

		}
	}

	else if (DMA1 -> ISR & DMA_ISR_TCIF3) //if full transfer complete
	{

		DMA1 -> IFCR |= DMA_IFCR_CTCIF3; //clear full transmission complete flag

		f_read(&wavefile, &wavBuffer1[256], 512, &br);

		for(int i = 256; i < 512; i++)
		{
			wavBuffer1[i] += 32767;
			wavBuffer1[i] /= 16;
		}

		DataSize -= 512;

		if (DataSize < 512)
		{
			DataSize = 0;
		}
	}

}


void config_DMA_DAC()
{

	/*-------------DMA Configurations---------------*/
	DMA1_Channel3 -> CCR &= ~(DMA_CCR_EN); //disable channel 3
	DMA1_Channel3 -> CPAR = (uint32_t) (&(DAC->DHR12R1)); //DAC 8-bit holding cell
	DMA1_Channel3 -> CMAR = (uint32_t) (wavBuffer1);
	DMA1_Channel3 -> CCR |= DMA_CCR_DIR; //memory to peripheral
	DMA1_Channel3 -> CNDTR = 512; //number of objects
	DMA1_Channel3 -> CCR |= DMA_CCR_MINC; //memory increment
	DMA1_Channel3 -> CCR |= DMA_CCR_MSIZE_0; //16-bit memory size
	DMA1_Channel3 -> CCR |= DMA_CCR_PSIZE_0; //16-bit peripheral size
	DMA1_Channel3 -> CCR |= DMA_CCR_CIRC; //circular buffer
	DMA1_Channel3 -> CCR |= DMA_CCR_PL; //high priority

    DMA1_Channel3 -> CCR |= DMA_CCR_TCIE; //full transfer complete flag enable
    DMA1_Channel3 -> CCR |= DMA_CCR_HTIE; //half transfer complete flag enable

    NVIC -> ISER[0] |= 1 << (DMA1_Channel2_3_IRQn);

	/*---------------DAC Configurations---------------*/
	DAC -> CR &= ~(DAC_CR_TSEL1_0 | DAC_CR_TSEL1_1 | DAC_CR_TSEL1_2); 	//Timer 6 trigger selection
	DAC -> CR |= DAC_CR_TEN1;
	DAC -> CR |= DAC_CR_DMAEN1; //DAC channel1 DMA enable
	DAC -> CR |= DAC_CR_EN1 ; //enable DAC
}


/************************************************************************/

void config_TIM6(uint32_t rate)
{

	TIM6 -> PSC = 2-1 ;

	TIM6 -> ARR = 544-1;

	TIM6 -> CR1 |= TIM_CR1_ARPE;

	TIM6 -> CR2 |= TIM_CR2_MMS_1; //update at trgo

	TIM6 -> CR1 |= TIM_CR1_CEN; //enable timer

}


/************************************************************************/
