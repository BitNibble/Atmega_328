/*********************************************************
	ATMEGA 328 DEV
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: Atmega 328
Update:	  2212026
**********************************************************/
#include "atmega328_dev.h"

/*******************************/
/**** THIRD HARDWARE LAYER ****/
/*******************************/
static dev_atmega328 atmega328_setup = {
	.gpwr   = (Atmega328GPWR_TypeDef*) 0x0000,
	.gpiar  = (Atmega328GPIAR_TypeDef*) 0x001A,
	.ac     = (Atmega328AnalogComparator_TypeDef*) 0x0050,
	.adc    = (Atmega328AnalogToDigitalConverter_TypeDef*) 0x0078,
	.cpu    = (Atmega328CPURegister_TypeDef*) 0x003E,
	.eeprom = (Atmega328Eeprom_TypeDef*) 0x003F,
	.exint  = (Atmega328ExternalInterrupt_TypeDef*) 0x003B,
	.gpiob  = (Atmega328PORTB_TypeDef*) 0x0023,
	.gpioc  = (Atmega328PORTC_TypeDef*) 0x0026,
	.gpiod  = (Atmega328PORTD_TypeDef*) 0x0029,
	.spi    = (Atmega328SerialPeripherialInterface_TypeDef*) 0x004C,
	.tc1    = (Atmega328TimerCounter1_TypeDef*) 0x0036,
	.tc0    = (Atmega328TimerCounter0_TypeDef*) 0x0035,
	.tc2    = (Atmega328TimerCounter2_TypeDef*) 0x0037,
	.twi    = (Atmega328TwoWireSerialInterface_TypeDef*) 0x00B8,
	.usart0 = (Atmega328Usart0_TypeDef*) 0x00C0,
	.wdt    = (Atmega328WatchdogTimer_TypeDef*) 0x0060
};

dev_atmega328* dev(void) { return &atmega328_setup; }

/*** EOF ***/

