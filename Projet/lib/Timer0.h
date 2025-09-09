/*
 * Classe permettant l'acces à la minuterie matérielle Timer0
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

#ifndef TIMER0_H
#define TIMER0_H

#include <avr/io.h> 
#include "Timer.h"

class Timer0 : public Timer {
public:
    Timer0(Prescaler prescaler, uint32_t CPUFrequence);
    ~Timer0();

    void startTimer(uint8_t cyclesPerSecond) override;
    void stopTimer() override;

    static Timer0* instance0;
};

#endif
