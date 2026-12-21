/*************************************************************************
	ANALOG (Interrupt-Driven Multi-Channel Oversampled ADC)
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: ATmega328 / ATmega328P
Date:     21/12/2026
*************************************************************************/
/*** Library ***/
#include "atmega328analog.h"
#include <stdarg.h>

/*** Variable ***/
static ADC0 setup_analog;

static volatile int ADC_VALUE[ADC_MAX_CHANNEL];
static volatile uint8_t ADC_CHANNEL_LIST[ADC_MAX_CHANNEL];
static volatile uint8_t ADC_N_CHANNEL;
static volatile uint8_t ADC_SELECTOR;
static volatile uint16_t adc_sample;
static volatile uint8_t adc_n_sample;

/*** Procedure and Function declaration ***/
int ANALOG_read(int selection);
void ANALOG_disable(void);
static void ADC_COMPLETE_ISR(void);

/*** Handler ***/
ADC0 adc_enable(uint8_t Vreff, uint8_t Divfactor, int n_channel, ...)
{
	va_list list;

	if(n_channel <= 0){
		n_channel = 1;
	} else if(n_channel > ADC_MAX_CHANNEL){
		n_channel = ADC_MAX_CHANNEL;
	}

	ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
	{
		// Power up ADC (PRADC = bit 0 of PRR) & release ACME comparator override
		cpu_reg()->prr.var &= ~(1 << PRADC);
		adc_reg()->adcsrb.par.acme = 0;

		ADC_N_CHANNEL = (uint8_t)n_channel;
		ADC_SELECTOR  = 0;
		adc_n_sample  = 0;
		adc_sample    = 0;

		// Voltage Reference (0 = AREF, 1 = AVcc, 3 = Internal 1.1V)
		adc_reg()->admux.var &= ~(3 << REFS0);
		switch(Vreff){
			case 0:
				setup_analog.par.VREFF = 0;
				break;
			case 1:
				adc_reg()->admux.var |= (1 << REFS0);
				setup_analog.par.VREFF = 1;
				break;
			case 3:
				adc_reg()->admux.var |= (3 << REFS0);
				setup_analog.par.VREFF = 3;
				break;
			default:
				adc_reg()->admux.var |= (1 << REFS0);
				setup_analog.par.VREFF = 1;
				break;
		}

		// Right-adjust 10-bit result
		adc_reg()->admux.var &= ~(1 << ADLAR);

		// Parse channel list & configure PC0..PC5 as high-Z analog inputs
		va_start(list, n_channel);
		for(uint8_t i = 0; i < ADC_N_CHANNEL; i++){
			uint8_t ch = (uint8_t)va_arg(list, int);
			ADC_CHANNEL_LIST[i] = ch;
			ADC_VALUE[i] = 0;

			if(ch <= 5){
				gpioc_reg()->ddr.var  &= ~(1 << ch);
				gpioc_reg()->port.var &= ~(1 << ch);
				adc_reg()->didr0.var  |= (1 << ch);
			}
		}
		va_end(list);

		// Select initial channel (supports ADC0..ADC7, 8 = Temp, 14 = 1.1V, 15 = GND)
		adc_reg()->admux.var = (adc_reg()->admux.var & ~ADC_MUX_MASK) | (ADC_CHANNEL_LIST[0] & ADC_MUX_MASK);

		// Prescaler
		adc_reg()->adcsra.var &= ~(7 << ADPS0);
		switch(Divfactor){
			case 2:
				adc_reg()->adcsra.var |= (1 << ADPS0);
				setup_analog.par.DIVISION_FACTOR = 2;
				break;
			case 4:
				adc_reg()->adcsra.var |= (1 << ADPS1);
				setup_analog.par.DIVISION_FACTOR = 4;
				break;
			case 8:
				adc_reg()->adcsra.var |= (3 << ADPS0);
				setup_analog.par.DIVISION_FACTOR = 8;
				break;
			case 16:
				adc_reg()->adcsra.var |= (1 << ADPS2);
				setup_analog.par.DIVISION_FACTOR = 16;
				break;
			case 32:
				adc_reg()->adcsra.var |= (5 << ADPS0);
				setup_analog.par.DIVISION_FACTOR = 32;
				break;
			case 64:
				adc_reg()->adcsra.var |= (6 << ADPS0);
				setup_analog.par.DIVISION_FACTOR = 64;
				break;
			case 128:
			default:
				adc_reg()->adcsra.var |= (7 << ADPS0);
				setup_analog.par.DIVISION_FACTOR = 128;
				break;
		}

		// Register callback with central IRQ layer
		irq()->adc->complete = ADC_COMPLETE_ISR;

		// V-table
		setup_analog.read    = ANALOG_read;
		setup_analog.disable = ANALOG_disable;

		// Enable ADC, clear stale ADIF, enable interrupt, and start first conversion
		adc_reg()->adcsra.var &= ~(1 << ADATE);
		adc_reg()->adcsrb.var &= ~(7 << ADTS0);
		adc_reg()->adcsra.var |= (1 << ADEN) | (1 << ADIF) | (1 << ADIE) | (1 << ADSC);
	}

	cpu_reg()->sreg.par.i = 1;

	return setup_analog;
}

ADC0* adc(void){ return &setup_analog; }

/*** Procedure and Function definition ***/
int ANALOG_read(int selection)
{
	int val;

	if(selection < 0 || selection >= ADC_N_CHANNEL){
		return 0;
	}

	ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
	{
		val = ADC_VALUE[selection];
	}
	return val;
}

void ANALOG_disable(void)
{
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
	{
		adc_reg()->adcsra.var &= ~((1 << ADEN) | (1 << ADIE) | (1 << ADIF));
		irq()->adc->complete = NULL;
		cpu_reg()->prr.var |= (1 << PRADC);
	}
}

/*** Interrupt ***/
static void ADC_COMPLETE_ISR(void)
{
	uint16_t raw = adc_reg()->adc.var;

	adc_sample += raw;
	adc_n_sample++;

	if(adc_n_sample >= (1 << ADC_NUMBER_SAMPLE)){
		ADC_VALUE[ADC_SELECTOR] = (int)(adc_sample >> ADC_NUMBER_SAMPLE);
		adc_sample   = 0;
		adc_n_sample = 0;

		if((ADC_SELECTOR + 1) < ADC_N_CHANNEL){
			ADC_SELECTOR++;
		} else {
			ADC_SELECTOR = 0;
		}
		adc_reg()->admux.var = (adc_reg()->admux.var & ~ADC_MUX_MASK) | (ADC_CHANNEL_LIST[ADC_SELECTOR] & ADC_MUX_MASK);
	}

	// Automatically trigger next conversion in background
	adc_reg()->adcsra.var |= (1 << ADSC);
}

/*** EOF ***/

