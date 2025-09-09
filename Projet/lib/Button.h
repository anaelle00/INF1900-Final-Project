/*
 * Classe permettant la gestion d'un bouton poussoir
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
 
#ifndef BUTTON_H
#define BUTTON_H

#include "Direction.h"
#include <avr/io.h>
#include <stdint.h>

class Button
{
public:
    Button( volatile uint8_t* pin, uint8_t pinIndex, bool inverted_ = false);

    bool isPressed() const;
    bool isReleased() const;
    bool readPin() const;
    void update(bool value);
    void setInterrupts( bool enabled = true ) const;
    static void debounce();

private:
    uint8_t getInterruptIndex_() const;

    volatile uint8_t* pin_;
    volatile bool isPressed_;
    uint8_t pinIndex_;
    bool inverted_;
};

#endif