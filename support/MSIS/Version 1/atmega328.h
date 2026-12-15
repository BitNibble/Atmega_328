/************************************************************************
	ATMEGA 328
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: Atmega328 by ETT ET-BASE
Update:   13012026
************************************************************************/
#ifndef _ATMEGA328_H_
	#define _ATMEGA328_H_

/*** Working Frequency ***/
#ifndef F_CPU
	#define F_CPU 8000000UL
#endif

/*** Library ***/
#include <avr/io.h>
#include <avr/boot.h>
#include <avr/fuse.h>
#include <avr/eeprom.h>
#include <avr/pgmspace.h>
#include <avr/interrupt.h>
#include <util/atomic.h>
#include <util/delay.h>

#include "atmega328_instance.h"

/*** Constant & Macro ***/
#define ZERO 0
#define ONE 1
#define TWO 2
#define NIBBLE_BITS 4
#define BYTE_BITS 8
#define WORD_BITS 16
#define DWORD_BITS 32
#define QWORD_BITS 64
#define SRAMSTART 0x0100
#define SRAMEND 0x08FF
// Macros for common operations
#define SET_REG(REG, HBITS)		(REG |= HBITS)
#define CLEAR_REG(REG, HBITS)	(REG &= ~HBITS)
#define READ_BIT(REG, BIT)		((REG >> BIT) & 1)
#define TOGGLE_REG(REG, HBITS)	(REG ^= HBITS)

/*******************************************************************/
/********************** ATMEGA 328 IMAGE **************************/
/*******************************************************************/
typedef struct {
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

/*********************************************************************/
/*************** Procedure and Function declaration ******************/
/*********************************************************************/
uint16_t readhlbyte(U_word reg);
uint16_t readlhbyte(U_word reg);
U_word writehlbyte(uint16_t val);
U_word writelhbyte(uint16_t val);
uint16_t swapbyte(uint16_t num);
uint16_t BAUDRATEnormal(uint32_t BAUD);
uint16_t BAUDRATEdouble(uint32_t BAUD);
uint16_t BAUDRATEsynchronous(uint32_t BAUD);
void Atmega328ClockPrescalerSelect(volatile uint8_t prescaler);
void Atmega328MoveInterruptsToBoot(void);

/*********************************************************************/
/*************** Procedure and Function declaration ******************/
/*********************************************************************/
void set_reg(volatile uint8_t* reg, uint8_t hbits);
void clear_reg(volatile uint8_t* reg, uint8_t hbits);
uint8_t get_reg_block(uint8_t reg, uint8_t size_block, uint8_t bit_n);
uint8_t get_reg_Msk(uint8_t reg, uint8_t Msk);
void write_reg_block(volatile uint8_t* reg, uint8_t size_block, uint8_t bit_n, uint8_t data);
void write_reg_Msk(volatile uint8_t* reg, uint8_t Msk, uint8_t data);
void set_reg_block(volatile uint8_t* reg, uint8_t size_block, uint8_t bit_n, uint8_t data);
void set_reg_Msk(volatile uint8_t* reg, uint8_t Msk, uint8_t data);
uint8_t get_bit_block(volatile uint8_t* reg, uint8_t size_block, uint8_t bit_n);
void set_bit_block(volatile uint8_t* reg, uint8_t size_block, uint8_t bit_n, uint8_t data);
/*** NULL Check ***/
int isPtrNull(void* ptr);
int isCharPtrFlush(void* ptr);
/*** Fall Threw Delay ***/
int ftdelayCycles(uint8_t lock_ID, unsigned int n_cycle);
void ftdelayReset(uint8_t ID);

#endif
/*** EOF ***/



