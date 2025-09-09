
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include "Timer.h"

Timer::Timer(Prescaler prescaler, uint32_t CPUFrequence)
    : prescaler_(prescaler), CPUFrequence_(CPUFrequence)
{
    switch (prescaler) {
        case PRESCALER1:
            prescalerValue_ = 1;
            break;
        case PRESCALER8:
            prescalerValue_ = 8;
            break;
        case PRESCALER64:
            prescalerValue_ = 64;
            break;
        case PRESCALER256:
            prescalerValue_ = 256;
            break;
        case PRESCALER1024:
            prescalerValue_ = 1024;
            break;
    }
}

uint8_t Timer::getCounter() const 
{ 
    return timerCounter_; 
}

void Timer::incrementCounter()
{
    timerCounter_++;
}