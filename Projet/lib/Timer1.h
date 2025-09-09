/*
 * Classe permettant l'acces à la minuterie matérielle Timer1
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

#ifndef TIMER1_H
#define TIMER1_H

#include <avr/io.h> 
#include "Timer.h"

class Timer1 : public Timer {
public:
    Timer1(Prescaler, uint32_t CPUFrequence);
    ~Timer1();

    void startTimer(uint8_t cyclesPerSecond) override;
    void stopTimer() override;

    static Timer1* instance1;
};

#endif
