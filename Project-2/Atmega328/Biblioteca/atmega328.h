/************************************************************************
	ATMEGA 328
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: Atmega328 by ETT ET-BASE
Date:   2212026
************************************************************************/
#ifndef _ATMEGA328_H_
#define _ATMEGA328_H_

/*** Working Frequency ***/
#ifndef F_CPU
#define F_CPU 8000000UL
#endif

/*** Constant & Macro ***/
#define SRAMSTART 0x0100U
#define SRAMEND   0x08FFU

/*** Library ***/
#include <avr/io.h>
#include "atmega328_dev.h"
#include "atmega328_irq.h"
#include <avr/boot.h>
#include <avr/fuse.h>
#include <avr/eeprom.h>
#include <avr/pgmspace.h>
#include <util/atomic.h>
#include <util/delay.h>

// Macros for common operations
#define SET_REG(REG, HBITS)    ((REG) |= (HBITS))
#define CLEAR_REG(REG, HBITS)  ((REG) &= (uint8_t)~(HBITS))
#define READ_BIT(REG, BIT)     (((REG) >> (BIT)) & 1U)
#define TOGGLE_REG(REG, HBITS) ((REG) ^= (HBITS))

/*********************************************************************/
/*************** Procedure and Function declaration ******************/
/*********************************************************************/
uint16_t readhlbyte(U_dbyte reg);
uint16_t readlhbyte(U_dbyte reg);
U_dbyte writehlbyte(uint16_t val);
U_dbyte writelhbyte(uint16_t val);
uint16_t swapbyte(uint16_t num);
uint16_t BAUDRATEnormal(uint32_t BAUD);
uint16_t BAUDRATEdouble(uint32_t BAUD);
uint16_t BAUDRATEsynchronous(uint32_t BAUD);
void Atmega328ClockPrescalerSelect(uint8_t prescaler);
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

