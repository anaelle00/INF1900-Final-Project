/*
 * Classe permettant l'acces à la minuterie matérielle
 * du microcontroleur ATMega16 de Atmel.
 *
 * Ecole Polytechnique de Montreal
 * Departement de genie informatique
 * Cours inf1900
 * Lily-Rose Arès, Charlotte Capistran-Champoux
 * Anaelle Mathé et Hana Taha
 *
 * Equipe 6174
 * 2025
 */

#ifndef TIMER_H
#define TIMER_H

#include <avr/io.h> 

enum Prescaler
    {
        PRESCALER1,
        PRESCALER8,
        PRESCALER64,
        PRESCALER256,
        PRESCALER1024
    };

class Timer {
protected:
    Timer(Prescaler, uint32_t CPUFrequence);

    uint8_t prescaler_;
    volatile uint8_t timerCounter_ = 0;
    uint32_t CPUFrequence_;
    uint16_t prescalerValue_;

public:
    virtual void startTimer(uint8_t cyclesPerSecond) = 0;
    virtual void stopTimer() = 0;

    Timer(const Timer&) = delete;
    Timer& operator=(const Timer&) = delete;

    uint8_t getCounter() const;
    void incrementCounter();

    friend class Sound;
};

#endif
