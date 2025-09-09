#include "Sound.h"
#include <avr/io.h>

Sound::Sound() {
    DDRB |= (1 << PB3) | (1 << PB2);
    PORTB &= ~(1 << PB2);
    TCCR0B = (1 << CS00) | (1 << CS01);
}

void Sound::playMusic(int index) {
    uint16_t frequency = notes[index]; 
    uint16_t top_value = (F_CPU / (2 * 64 * frequency)) - 1;
    OCR0A = top_value;
    TCCR0A = (1 << COM0A0) | (1 << WGM01);
    TCCR0B = (1 << CS00) | (1 << CS01);
}

void Sound::stopMusic() {
    TCCR0A &= ~(1 << COM0A0);
}

