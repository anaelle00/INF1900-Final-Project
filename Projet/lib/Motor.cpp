#include "Motor.h"
#define F_CPU 8000000UL
#include <util/delay.h>

Motor::Motor(uint8_t leftDirPin, uint8_t leftPwmPin,
             uint8_t rightDirPin, uint8_t rightPwmPin)
    : leftDirPin(leftDirPin), leftPwmPin(leftPwmPin),
      rightDirPin(rightDirPin), rightPwmPin(rightPwmPin)
{
    DDRD |= (1 << leftDirPin) | (1 << leftPwmPin)
          | (1 << rightDirPin) | (1 << rightPwmPin);

    TCCR1A |= (1 << WGM10) | (1 << COM1A1) | (1 << COM1B1);
    TCCR1B |= (1 << CS11);
    TCCR1C = 0;

    OCR1A = 0;
    OCR1B = 0;
}

void Motor::setDirection(Direction direction)
{
    switch(direction) {
        case Direction::FORWARD:
            PORTD &= ~(1 << leftDirPin);
            PORTD &= ~(1 << rightDirPin);
            break;
        case Direction::BACKWARD:
            PORTD |= (1 << leftDirPin);
            PORTD |= (1 << rightDirPin);
            break;
        case Direction::LEFT:
            PORTD |= (1 << leftDirPin);
            PORTD &= ~(1 << rightDirPin);
            break;
        case Direction::RIGHT:
            PORTD &= ~(1 << leftDirPin);
            PORTD |= (1 << rightDirPin);
            break;
        case Direction::NONE:
            break;
    }
}

void Motor::setLeftSpeed(uint8_t speedPercent)
{
    if (speedPercent > 100)
        speedPercent = 100;

    uint8_t pwmValue = (speedPercent * 255) / 100;
    OCR1B = pwmValue;
}

void Motor::setRightSpeed(uint8_t speedPercent)
{
    if (speedPercent > 100)
        speedPercent = 100;

    uint8_t pwmValue = (speedPercent * 255) / 100;
    OCR1A = pwmValue;
}

void Motor::move(Direction direction, uint8_t speedPercent)
{
    if (!isMoving)
        kickstart(direction);
    setDirection(direction);
    setLeftSpeed(speedPercent);
    setRightSpeed(speedPercent);
    isMoving = true;
}

void Motor::move(Direction direction, uint8_t leftSpeedPercent, uint8_t rightSpeedPercent)
{
    if (!isMoving)
        kickstart(direction);
    setDirection(direction);
    setLeftSpeed(leftSpeedPercent);
    setRightSpeed(rightSpeedPercent);
    isMoving = true;
}

void Motor::stop()
{
    OCR1A = 0;
    OCR1B = 0;
    PORTD &= ~((1 << leftPwmPin) | (1 << rightPwmPin));
    isMoving = false;
}

void Motor::kickstart(Direction direction)
{
    setDirection(direction);
    setLeftSpeed(100);
    setRightSpeed(100);
    _delay_ms(40);
}