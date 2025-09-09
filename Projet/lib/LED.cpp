#include "LED.h"
#define F_CPU 8000000
#include <util/delay.h>

LED::LED(volatile uint8_t& ddr, volatile uint8_t& port, uint8_t pin0, uint8_t pin1) : 
    ddr(ddr), port(port), pin0(pin0), pin1(pin1) 
{
    ddr |= (1 << pin0) | (1 << pin1);
}

LED::~LED() {}

void LED::setRed() 
{
    port = (port & ~(1 << pin0)) | (1 << pin1);
}

void LED::setGreen() 
{
    port = (port & ~(1 << pin1)) | (1 << pin0);
}

void LED::turnOff() 
{
    port &= ~(1 << pin0) & ~(1 << pin1);
}

void LED::setColor(LEDColor color)
{
    switch (color) {
        case LEDColor::RED:
            setRed();
            break;
        case LEDColor::GREEN:
            setGreen();
            break;
        case LEDColor::OFF:
        default:
            turnOff();
            break;
    }
}

void LED::flash(LEDColor color1, LEDColor color2, uint16_t frequencyHz, uint16_t durationMs) 
{
    uint16_t periodMs = 1000 / frequencyHz;
    uint16_t halfPeriod = periodMs / 2;
    uint16_t iterations = durationMs / periodMs;

    for (uint16_t i = 0; i < iterations; i++) {
        setColor(color1);
        for (uint16_t j = 0; j < halfPeriod ; j++) {
            _delay_ms(1); 
        }
        setColor(color2);
        for (uint16_t j = 0; j < halfPeriod ; j++) {
            _delay_ms(1);  
        }
    }
    turnOff();
}




