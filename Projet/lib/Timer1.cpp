
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include "Timer.h"
#include "Timer1.h"
#include "Usart.h"

Usart usartTimer1;

Timer1* Timer1::instance1 = nullptr;

Timer1::Timer1(Prescaler prescaler, uint32_t CPUFrequence) :
    Timer(prescaler, CPUFrequence)
{   
    if (instance1 != nullptr) {
        usartTimer1.print("Le timer 1 a déjà été instancié");
    }
    
    instance1 = this;

    TCCR1A = 0;
    TCCR1B = (1 << WGM12);
    TCCR1C = 0;
    TIMSK1 = (1 << OCIE1A);
    
    switch (prescaler) {
        case Prescaler::PRESCALER1:
            TCCR1B |= (1 << CS10);
            TCCR1B &= ~(1 << CS11) & ~(1 << CS12);
            break;
        case Prescaler::PRESCALER8:
            TCCR1B |= (1 << CS11);
            TCCR1B &= ~(1 << CS10) & ~(1 << CS12);
            break;
        case Prescaler::PRESCALER64:
            TCCR1B |= (1 << CS10) | (1 << CS11);
            TCCR1B &= ~(1 << CS12);
            break;
        case Prescaler::PRESCALER256:
            TCCR1B |= (1 << CS12);
            TCCR1B &= ~(1 << CS10) & ~(1 << CS11);
            break;
        case Prescaler::PRESCALER1024:
            TCCR1B |= (1 << CS10) | (1 << CS12);
            TCCR1B &= ~(1 << CS11);
            break;
    }
}

Timer1::~Timer1()
{
    instance1 = nullptr;
}

void Timer1::startTimer(uint8_t cyclesPerSecond)
{
    TCNT1 = 0;

    timerCounter_ = 0;

    const uint16_t timerCycle = CPUFrequence_ / prescalerValue_;

    if(timerCycle/cyclesPerSecond > 65025)
        usartTimer1.print("La valeur du timer 1 ne peut pas excéder 65025");

    OCR1A = timerCycle / cyclesPerSecond;
}

void Timer1::stopTimer()
{
    TCCR1A &= ~(1 << COM1A0);
}

ISR (TIMER1_COMPA_vect) {
    if (Timer1::instance1) {
        Timer1::instance1->incrementCounter();
    }
}