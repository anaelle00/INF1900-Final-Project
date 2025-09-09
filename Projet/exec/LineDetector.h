/*
 * Classe permettant la detection des lignes.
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

#ifndef LINE_DETECTOR_H
#define LINE_DETECTOR_H

#include <avr/io.h>
#include <stdbool.h>
#include "Direction.h"

class LineDetector {
public:

    LineDetector(uint8_t leftPin, uint8_t centerLeftPin, uint8_t centerPin,
                 uint8_t centerRightPin, uint8_t rightPin);

    bool leftActive();
    bool centerLeftActive();
    bool centerActive();
    bool centerRightActive();
    bool rightActive();
    void updateLastDirection();
    
    bool isLost();
    bool isIntersectionDetected();
    bool isOnLine();
    bool fullIntersectionDetected();
    Direction lastDirection() const;
    

private:
    bool readPin(uint8_t pin);

    uint8_t leftPin;
    uint8_t centerLeftPin;
    uint8_t centerPin;
    uint8_t centerRightPin;
    uint8_t rightPin;

    Direction lastDirection_;
};

#endif
