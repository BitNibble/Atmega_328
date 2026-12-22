/************************************************************************
	ATMEGA 328 INSTANCE
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: Atmega328 by ETT ET-BASE
Date:   22122026
************************************************************************/
#ifndef _ATMEGA328_INSTANCE_H_
	#define _ATMEGA328_INSTANCE_H_

/*** Library ***/
#include "atmega328_register.h"

#define ZERO 0
#define ONE 1UL
#define TWO 2UL
#define NIBBLE_BITS 4UL
#define BYTE_BITS 8UL
#define DBYTE_BITS 16UL
#define WORD_BITS 32UL

/*****************************/
/**** SECOND HARDWARE LAYER ****/
/*****************************/
// GPWR
typedef volatile struct {
	uint8_t r0; // 0x00
	uint8_t r1; // 0x01
	uint8_t r2; // 0x02
	uint8_t r3; // 0x03
	uint8_t r4; // 0x04
	uint8_t r5; // 0x05
	uint8_t r6; // 0x06
	uint8_t r7; // 0x07
	uint8_t r8; // 0x08
	uint8_t r9; // 0x09
	uint8_t r10; // 0x0A
	uint8_t r11; // 0x0B
	uint8_t r12; // 0x0C
	uint8_t r13; // 0x0D
	uint8_t r14; // 0x0E
	uint8_t r15; // 0x0F
	uint8_t r16; // 0x10
	uint8_t r17; // 0x11
	uint8_t r18; // 0x12
	uint8_t r19; // 0x13
	uint8_t r20; // 0x14
	uint8_t r21; // 0x15
	uint8_t r22; // 0x16
	uint8_t r23; // 0x17
	uint8_t r24; // 0x18
	uint8_t r25; // 0x19
} Atmega328GPWR_TypeDef;

typedef volatile struct {
	U_dbyte X; // 0x1A 0x1B
	U_dbyte Y; // 0x1C 0x1D
	U_dbyte Z; // 0x1E 0x1F
} Atmega328GPIAR_TypeDef;

// Analog Comparator (AC)
typedef volatile struct {
	ACSR_Type acsr; // 0x50 [acsr]
	uint8_t fill0[46]; // (0x7F - 0x50) - 1
	DIDR1_Type didr1; // 0x7F
} Atmega328AnalogComparator_TypeDef;

// Analog to Digital Converter (ADC)
typedef volatile struct {
	U_dbyte adc; // 0x78 0x79
	ADCSRA_Type adcsra; // 0x7A
	ADCSRB_Type adcsrb; // 0x7B
	ADMUX_Type admux; // 0x7C
	uint8_t fill0; // (0x7E - 0x7C) - 1
	DIDR0_Type didr0; // 0x7E
} Atmega328AnalogToDigitalConverter_TypeDef;

// CPU Register (CPU)
typedef volatile struct {
	U_byte gpior0; // 0x3E
	uint8_t fill0[11]; // (0x4A - 0x3E) - 1
	U_byte gpior1; // 0x4A
	U_byte gpior2; // 0x4B
	uint8_t fill1[7]; // (0x53 - 0x4B) - 1
	SMCR_Type smcr; // 0x53
	MCUSR_Type mcusr; // 0x54
	MCUCR_Type mcucr; // 0x55
	uint8_t fill2; // (0x57 - 0x55) - 1
	SPMCSR_Type spmcsr; // 0x57
	uint8_t fill3[5]; // (0x5D - 0x57) - 1
	U_dbyte sp; // 0x5D 0x5E
	SREG_Type sreg; // 0x5F
	uint8_t fill4; // (0x61 - 0x5F) - 1
	CLKPR_Type clkpr; // 0x61
	uint8_t fill5[2]; // (0x64 - 0x61) - 1
	PRR_Type prr; // 0x64
	uint8_t fill6; // (0x66 - 0x64) - 1
	U_byte osccal; // 0x66
} Atmega328CPURegister_TypeDef;

// EEPROM (EEPROM)
typedef volatile struct {
	EECR_Type eecr; // 0x3F
	U_byte eedr; // 0x40
	U_dbyte eear; // 0x41 0x42
} Atmega328Eeprom_TypeDef;

// External Interrupt (EXINT)
typedef volatile struct {
	PCIFR_Type pcifr; // 0x3B
	EIFR_Type eifr; // 0x3C
	EIMSK_Type eimsk; // 0x3D
	uint8_t fill0[42]; // (0x68 - 0x3D) - 1
	PCICR_Type pcicr; // 0x68
	EICRA_Type eicra; // 0x69
	uint8_t fill1; // (0x6B - 0x69) - 1
	PCMSK0_Type pcmsk0; // 0x6B
	PCMSK1_Type pcmsk1; // 0x6C
	PCMSK2_Type pcmsk2; // 0x6D
} Atmega328ExternalInterrupt_TypeDef;

// I/O Port (PORTB)
typedef volatile struct {
	U_byte pin; // 0x23
	U_byte ddr; // 0x24
	U_byte port; //0x25
} Atmega328PORTB_TypeDef;

// I/O Port (PORTC)
typedef volatile struct {
	U_byte pin; // 0x26
	U_byte ddr; // 0x27
	U_byte port; // 0x28
} Atmega328PORTC_TypeDef;

// I/O Port (PORTD)
typedef volatile struct {
	U_byte pin; // 0x29
	U_byte ddr; // 0x2A
	U_byte port; // 0x2B
} Atmega328PORTD_TypeDef;

// Serial Peripheral Interface (SPI)
typedef volatile struct {
	SPCR_Type spcr; // 0x4C
	SPSR_Type spsr; // 0x4D
	U_byte spdr; // 0x4E
} Atmega328SerialPeripherialInterface_TypeDef;

// Timer/Counter, 16-bit (TC1)
typedef volatile struct {
	TIFR1_Type tifr1; // 0x36
	uint8_t fill0[12]; // (0x43 - 0x36) - 1
	GTCCR_Type gtccr; // 0x43
	uint8_t fill1[43]; // (0x6F - 0x43) - 1
	TIMSK1_Type timsk1; // 0x6F
	uint8_t fill2[16]; // (0x80 - 0x6F) - 1
	TCCR1A_Type tccr1a; // 0x80
	TCCR1B_Type tccr1b; // 0x81
	TCCR1C_Type tccr1c; // 0x82
	uint8_t fill3; // (0x84 - 0x82) - 1
	U_dbyte tcnt1; // 0x84 0x85
	U_dbyte icr1; // 0x86 0x87
	U_dbyte ocr1a; // 0x88 0x89
	U_dbyte ocr1b; // 0x8A 0x8B
} Atmega328TimerCounter1_TypeDef;

// Timer/Counter, 8-bit A sync (TC0)
typedef volatile struct {
	TIFR0_Type tifr0; // 0x35
	uint8_t fill0[13]; // (43 - 35) - 1
	GTCCR_Type gtccr; // 0x43
	TCCR0A_Type tccr0a; // 0x44
	TCCR0B_Type tccr0b; // 0x45
	U_byte tcnt0; // 0x46
	U_byte ocr0a; // 0x47
	U_byte ocr0b; // 0x48
	uint8_t fill1[37]; // (6E - 48) - 1
	TIMSK0_Type timsk0; // 0x6E
} Atmega328TimerCounter0_TypeDef;

// Timer/Counter, 8-bit (TC2)
typedef volatile struct {
	TIFR2_Type tifr2; // 0x37
	uint8_t fill0[11]; // (0x43 - 0x37) - 1
	GTCCR_Type gtccr; // 0x43
	uint8_t fill1[44]; // (0x70 - 0x43) - 1
	TIMSK2_Type timsk2; // 0x70
	uint8_t fill2[63]; // (0xB0 - 0x70) - 1
	TCCR2A_Type tccr2a; // 0xB0
	TCCR2B_Type tccr2b; // 0xB1
	U_byte tcnt2; // 0xB2
	U_byte ocr2a; // 0xB3
	U_byte ocr2b; // 0xB4
	uint8_t fill3; // (0xB6 - 0xB4) - 1
	ASSR_Type assr; // 0xB6
} Atmega328TimerCounter2_TypeDef;

// Two Wire Serial Interface (TWI)
typedef volatile struct {
	U_byte twbr; // 0xB8
	TWSR_Type twsr; // 0xB9
	TWAR_Type twar; // 0xBA
	U_byte twdr; // 0xBB
	TWCR_Type twcr; // 0xBC
	TWAMR_Type twamr; // 0xBD
} Atmega328TwoWireSerialInterface_TypeDef;

// USART (USART0)
typedef volatile struct {
	UCSR0A_Type ucsr0a; // 0xC0
	UCSR0B_Type ucsr0b; // 0xC1
	UCSR0C_Type ucsr0c; // 0xC2
	uint8_t fill0; // (0xC4 - 0xC2) - 1
	U_dbyte ubrr0; // 0xC4 0xC5
	U_byte udr0; // 0xC6
} Atmega328Usart0_TypeDef;

// Watchdog Timer (WDT)
typedef volatile struct {
	WDTCSR_Type wdtcsr; // 0x60 [wdtcsr]
} Atmega328WatchdogTimer_TypeDef;

#endif
/*** EOF ***/

