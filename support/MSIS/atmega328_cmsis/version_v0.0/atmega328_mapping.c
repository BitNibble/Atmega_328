/********************************************************************
	ATMEGA 328 MAPPING
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: Atmega328 by ETT ET-BASE
Update:   01/01/2024
*********************************************************************/
/****** Comment:
	Virtual Image Atmega 328 mapping and linking.
*********************************************************************/
/*** File Library ***/
#include "atmega328_mapping.h"

static ATMEGA328 setup_atmega328;

/*** File Procedure & Function ***/
ATMEGA328 atmega328_enable(void){
	/***GPWR***/
	setup_atmega328.gpwr_reg = dev()->gpwr;
	/***AC***/
	setup_atmega328.ac_reg = dev()->ac;
	/***ADC***/
	setup_atmega328.adc_reg = dev()->adc;
	#if defined(_ANALOG_MODULE_)
		setup_atmega328.adc_enable = adc_enable;
		setup_atmega328.adc = adc();
	#endif
	/***CPU***/
	setup_atmega328.cpu_reg = dev()->cpu;
	/***EEPROM***/
	setup_atmega328.eeprom_reg = dev()->eeprom;
	#if defined(_EEPROM_MODULE_)
		setup_atmega328.eeprom_enable = eeprom_enable;
		setup_atmega328.eeprom = eeprom();
	#endif
	/***EXINT***/
	setup_atmega328.exint_reg = dev()->exint;
	#if defined(_INTERRUPT_MODULE_)
		setup_atmega328.exint_enable = exint_enable;
		setup_atmega328.exint = exint();
	#endif
	/***PORTB***/
	setup_atmega328.gpiob_reg = dev()->gpiob;
	/***PORTC***/
	setup_atmega328.gpioc_reg = dev()->gpioc;
	/***PORTD***/
	setup_atmega328.gpiod_reg = dev()->gpiod;
	/***SPI***/
	setup_atmega328.spi_reg = dev()->spi;
	#if defined(_SPI_MODULE_)
		setup_atmega328.spi_enable = spi_enable;
		setup_atmega328.spi = spi();
	#endif
	/***TC1***/
	setup_atmega328.tc1_reg = dev()->tc1;
	#if defined(_TIMER1_MODULE_)
		setup_atmega328.tc1_enable = tc1_enable;
		setup_atmega328.tc1 = tc1();
	#endif
	/***TC0***/
	setup_atmega328.tc0_reg = dev()->tc0;
	#if defined(_TIMER0_MODULE_)
		setup_atmega328.tc0_enable = tc0_enable;
		setup_atmega328.tc0 = tc0();
	#endif
	/***TC2***/
	setup_atmega328.tc2_reg = dev()->tc2;
	#if defined(_TIMER2_MODULE_)
		setup_atmega328.tc2_enable = tc2_enable;
		setup_atmega328.tc2 = tc2();
	#endif
	/***TWI***/
	setup_atmega328.twi_reg = dev()->twi;
	#if defined(_TWI_MODULE_)
		setup_atmega328.twi_enable = twi_enable;
		setup_atmega328.twi = twi();
	#endif
	/***USART***/
	setup_atmega328.usart0_reg = dev()->usart0;
	#if defined(_USART0_MODULE_)
		setup_atmega328.usart0_enable = usart0_enable;
	#endif
	/***WDT***/
	setup_atmega328.wdt_reg = dev()->wdt;
	/*** Pointer Function***/
	setup_atmega328.Clock_Prescaler_Select = Atmega328ClockPrescalerSelect;
	setup_atmega328.Move_Interrupts_To_Boot = Atmega328MoveInterruptsToBoot;
	
	return setup_atmega328;
}

ATMEGA328* atmega328(void){ return &setup_atmega328; }

/******
1º Sequence
2º Scope
3º Pointer and Variable
4º Casting
******/

/*** EOF ***/

