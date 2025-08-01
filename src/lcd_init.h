/*
 * lcd_init.h
 *
 *  Created on: Apr 21, 2019
 *      Author: harri613
 */

#ifndef LCD_INIT_H_
#define LCD_INIT_H_

#include <stdlib.h>
#include <stdio.h>
#include "stm32f0xx.h"
#include "stm32f0_discovery.h"


void spi_init_lcd(void);
void spi_cmd(char b);
void spi_data(char b);
void display1(const char *s);
void display2(const char *s);
void lcd_startup(void);
void button_init();


#endif /* LCD_INIT_H_ */
