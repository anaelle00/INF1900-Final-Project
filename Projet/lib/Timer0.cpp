#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include "Timer.h"
#include "Timer0.h"
#include "Usart.h"

Usart usartTimer0;

Timer0* Timer0::instance0 = nullptr;

Timer0::Timer0(Prescaler prescaler, uint32_t CPUFrequence) :
    Timer(prescaler, CPUFrequence)
{
    if (instance0 != nullptr) {
        usartTimer0.print("Le timer 0 a déjà été instancié");
    }

    instance0 = this;

    TCCR0A = 0;
    TCCR0B = (1 << WGM02);
    TIMSK0 = (1 << OCIE0A);

    switch (prescaler) {
        case Prescaler::PRESCALER1:
            TCCR0B |= (1 << CS00);
            TCCR0B &= ~(1 << CS01) & ~(1 << CS02);
            break;
        case Prescaler::PRESCALER8:
            TCCR0B |= (1 << CS01);
            TCCR0B &= ~(1 << CS00) & ~(1 << CS02);
            break;
        case Prescaler::PRESCALER64:
            TCCR0B |= (1 << CS00) | (1 << CS01);
            TCCR0B &= ~(1 << CS02);
            break;
        case Prescaler::PRESCALER256:
            TCCR0B |= (1 << CS02);
            TCCR0B &= ~(1 << CS00) & ~(1 << CS01);
            break;
        case Prescaler::PRESCALER1024:
            TCCR0B |= (1 << CS00) | (1 << CS02);
            TCCR0B &= ~(1 << CS01);
            break;
    }
}

Timer0::~Timer0()
{
    instance0 = nullptr;
}

void Timer0::startTimer(uint8_t cyclesPerSecond)
{
    TCNT0 = 0;
    timerCounter_ = 0;

    const uint16_t timerCycle = CPUFrequence_ / prescalerValue_;

    if(timerCycle/cyclesPerSecond > 255)
        usartTimer0.print("La valeur du timer 0 ne peut pas excéder 255");

    OCR0A = timerCycle / cyclesPerSecond;

    TCCR0A |= (1 << COM0A0); 
}

void Timer0::stopTimer()
{
    TCCR0A &= ~((1 << COM0A1) | (1 << COM0A0));
}

ISR(TIMER0_COMPA_vect)
{
    if (Timer0::instance0) {
        Timer0::instance0->incrementCounter();
    }
}