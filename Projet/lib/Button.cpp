
#include "Button.h"
#include "LED.h"
#include <assert.h>
#define F_CPU 8000000UL
#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/delay.h>

static const uint8_t DEBOUNCE_DELAY_MS = 10;

Button::Button(volatile uint8_t* pin, uint8_t pinIndex, bool inverted)
    : pin_(pin)
    , isPressed_(false)
    , pinIndex_(pinIndex)
    , inverted_(inverted)
{
    volatile uint8_t* ddrx = pin_ - 1;
    *ddrx &= ~( 1 << pinIndex_ );
}

bool Button::isPressed() const
{
    return inverted_ ? !(*pin_ & (1 << pinIndex_)) : (*pin_ & (1 << pinIndex_));
}

bool Button::isReleased() const
{
    return !isPressed_;
}

bool Button::readPin() const
{
    return *pin_ & ( 1 << pinIndex_ );
}

void Button::update(bool value)
{
    isPressed_ = value;
}

void Button::debounce()
{
    _delay_ms(DEBOUNCE_DELAY_MS);
}

void Button::setInterrupts(bool enabled) const
{
    assert( ( pinIndex_ == 2 && ( pin_ == &PIND || pin_ == &PINB ) ) ||
            ( pinIndex_ == 3 && pin_ == &PIND ) );
    uint8_t interruptIndex = getInterruptIndex_();
    if ( enabled ) {
        EIMSK |= ( 1 << interruptIndex );
    }
    else {
        EIMSK &= ~( 1 << interruptIndex );
    }
}

uint8_t Button::getInterruptIndex_() const
{
    assert( ( pinIndex_ == 2 && ( pin_ == &PIND || pin_ == &PINB ) ) ||
            ( pinIndex_ == 3 && pin_ == &PIND ) );
    if ( pin_ == &PINB ) {
        return INT2;
    }
    else {
        switch ( pinIndex_ ) {
            case PD2:
                return INT0;

            case PD3:
                return INT1;
        }
    }
    return 0xFF;
}