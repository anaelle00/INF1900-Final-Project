/*
 * Classe permettant l'émission de sons selon la charte des
 * notes MIDI, sur le piezoélectrique connecté au atmega324pa.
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

#ifndef TIMER2_H
#define TIMER2_H

#include <avr/io.h> 

class Timer2 : public Timer {
public:
    Timer2(Prescaler, uint32_t CPUFrequence);
    ~Timer2();

    void startTimer(uint8_t cyclesPerSecond) override;
    void stopTimer() override;

    static Timer2* instance2;
};

#endif
