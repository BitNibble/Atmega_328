/************************************************************************
	ATMEGA 328 DEV
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: Atmega328 by ETT ET-BASE
Update:   2212026
************************************************************************/
#ifndef _ATMEGA328_DEV_H_
	#define _ATMEGA328_DEV_H_
	
#include "atmega328_instance.h"

/*******************************************************************/
/********************** ATMEGA 328 IMAGE **************************/
/*******************************************************************/
typedef const struct {
	//		Second Layer
	Atmega328GPWR_TypeDef* const gpwr;
	Atmega328GPIAR_TypeDef* const gpiar;
	Atmega328AnalogComparator_TypeDef* const ac;
	Atmega328AnalogToDigitalConverter_TypeDef* const adc;
	Atmega328CPURegister_TypeDef* const cpu;
	Atmega328Eeprom_TypeDef* const eeprom;
	Atmega328ExternalInterrupt_TypeDef* const exint;
	Atmega328PORTB_TypeDef* const gpiob;
	Atmega328PORTC_TypeDef* const gpioc;
	Atmega328PORTD_TypeDef* const gpiod;
	Atmega328SerialPeripherialInterface_TypeDef* const spi;
	Atmega328TimerCounter1_TypeDef* const tc1;
	Atmega328TimerCounter0_TypeDef* const tc0;
	Atmega328TimerCounter2_TypeDef* const tc2;
	Atmega328TwoWireSerialInterface_TypeDef* const twi;
	Atmega328Usart0_TypeDef* const usart0;
	Atmega328WatchdogTimer_TypeDef* const wdt;
} dev_atmega328;

/*** Global Header ***/
dev_atmega328* dev(void);

#endif
/*** EOF ***/



