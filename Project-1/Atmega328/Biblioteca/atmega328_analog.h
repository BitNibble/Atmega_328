/************************************************************************
	ANALOG (Interrupt-Driven Multi-Channel Oversampled ADC)
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: ATmega328 / ATmega328P
Date:     21/12/2026
************************************************************************/
#ifndef _ATMEGA328_ANALOG_H_
	#define _ATMEGA328_ANALOG_H_

/*** Library ***/
#include "atmega328.h"

/*** Constant & Macro ***/
#if !defined(__AVR_ATmega328__) && !defined(__AVR_ATmega328P__)
	#error "Not ATmega328 / ATmega328P"
#endif

#ifndef GLOBAL_INTERRUPT_ENABLE
	#define GLOBAL_INTERRUPT_ENABLE 7
#endif

#define ADC_MAX_CHANNEL   8   // ADC0..ADC7 (plus internal bandgap 14 / GND 15)
#define ADC_NUMBER_SAMPLE 2   // 2^ADC_NUMBER_SAMPLE samples averaged per reading (0..4)
#define ADC_MUX_MASK      0x0F

/*** Parameter ***/
typedef struct {
	uint8_t VREFF;
	uint8_t DIVISION_FACTOR;
} analog_parameter;

/*** Handler ***/
typedef struct {
	analog_parameter par;

	// V-table
	int (*read)(int selection);
	void (*disable)(void);
} ADC0;

ADC0 adc_enable(uint8_t Vreff, uint8_t Divfactor, int n_channel, ...);
ADC0* adc(void);

#endif
/*** EOF ***/

