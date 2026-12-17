#include "atmega328.h"
#include "atmega328_irq.h"

void on_timer1_compa(void) {
    dev()->portb->port.par.b5 ^= 1;
}

void on_usart0_rx(void) {
    uint8_t rx = dev()->usart0->udr0.var;
    // process rx
}

int main(void) {
    irq()->timer->timer1->compa = on_timer1_compa;
    irq()->uart->usart0->rxc    = on_usart0_rx;

    sei();
    while (1) {
    }
}

