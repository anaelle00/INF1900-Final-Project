
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include "Timer.h"
#include "Timer2.h"
#include "Usart.h"

Usart usartTimer2;

Timer2* Timer2::instance2 = nullptr;

Timer2::Timer2(Prescaler prescaler, uint32_t CPUFrequence) :
    Timer(prescaler, CPUFrequence)
{
    if (instance2 != nullptr) {
        usartTimer2.print("Le timer 2 a déjà été instancié");
    }

    instance2 = this;

    TCCR2A = 0;
    TCCR2B = (1 << WGM22);
    TIMSK2 = (1 << OCIE2A);

    switch (prescaler) {
        case Prescaler::PRESCALER1:
            TCCR2B |= (1 << CS20);
            TCCR2B &= ~(1 << CS21) & ~(1 << CS22);
            break;
        case Prescaler::PRESCALER8:
            TCCR2B |= (1 << CS21);
            TCCR2B &= ~(1 << CS20) & ~(1 << CS22);
            break;
        case Prescaler::PRESCALER64:
            TCCR2B |= (1 << CS20) | (1 << CS21);
            TCCR2B &= ~(1 << CS22);
            break;
        case Prescaler::PRESCALER256:
            TCCR2B |= (1 << CS22);
            TCCR2B &= ~(1 << CS20) & ~(1 << CS21);
            break;
        case Prescaler::PRESCALER1024:
            TCCR2B |= (1 << CS20) | (1 << CS22);
            TCCR2B &= ~(1 << CS21);
            break;
    }
}

Timer2::~Timer2()
{
    instance2 = nullptr;
}

void Timer2::startTimer(uint8_t cyclesPerSecond)
{
    TCNT2 = 0;
    timerCounter_ = 0;

    const uint16_t timerCycle = CPUFrequence_ / prescalerValue_;
    
    if(timerCycle/cyclesPerSecond > 255)
        usartTimer2.print("La valeur du timer 2 ne peut pas excéder 255");
    
    OCR2A = timerCycle / cyclesPerSecond;
}

void Timer2::stopTimer()
{
    TCCR2A &= ~(1 << COM2A0);
}

ISR(TIMER2_COMPA_vect)
{
    if (Timer2::instance2) {
        Timer2::instance2->incrementCounter();
    }
}
