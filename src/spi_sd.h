/*
 * spi_sd.h
 *
 *  Created on: Apr 20, 2019
 *      Author: oweng
 */

#ifndef SPI_SD_H_
#define SPI_SD_H_


#include <stdlib.h>
#include <stdio.h>
#include "stm32f0xx.h"
#include "stm32f0_discovery.h"
#include "ff.h"
#include "ffconf.h"
#include "wavheader.h"

char SDCARD_CMD(char cmd, long arg);
char SDCARD_ACMD(char cmd, long arg);
char SDCARD_INIT();

void nano_wait(unsigned int n);
char sd_spi();

void CS_MOSI_HIGH();
void CS_MOSI_LOW();
void CS_Low();
void CS_High();

void bitBang_Init();
void SPI_Initialize();

char comm(char data);

FATFS FatFs;		/* FatFs work area needed for each volume */
FIL Fil;			/* File object needed for each open file */
DIR Dir;

/******************************************************************/
// SD Commands
/******************************************************************/

#define CMD0     (0)     /* GO_IDLE_STATE */
#define CMD1     (1)     /* SEND_OP_COND */
#define CMD8     (8)     /* SEND_IF_COND */
#define CMD9     (9)     /* SEND_CSD */
#define CMD10    (10) 	  /* SEND_CID */
#define CMD12    (12)    /* STOP_TRANSMISSION */
#define CMD16    (16)    /* SET_BLOCKLEN */
#define CMD17    (17)    /* READ_SINGLE_BLOCK */
#define CMD18    (18)    /* READ_MULTIPLE_BLOCK */
#define CMD23    (23)    /* SET_BLOCK_COUNT */
#define CMD41    (41)    /* SEND_OP_COND (ACMD) */
#define CMD55    (55)    /* APP_CMD */
#define CMD58    (58)    /* READ_OCR */
/******************************************************************/


uint8_t  fac_us;
typedef unsigned char	BYTE;


#endif /* SPI_SD_H_ */
