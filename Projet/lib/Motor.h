/*
 * Cette classe permet de contrôler les 
 * roues du robot pour le faire avancer, reculer, tourner et arrêter.
 *
 * Ecole Polytechnique de Montreal
 * Departement de genie informatique
 * Cours inf1900
 * Lily-Rose Arès, Charlotte Capistran-Champoux
 * Anaelle Mathé et Hana Taha
 *
 * Equipe 6174
 * 2025
 *
 */

#ifndef MOTOR_H
#define MOTOR_H

#include <avr/io.h>
#include "Direction.h"

class Motor {
public:
    Motor(uint8_t leftDirPin, uint8_t leftPwmPin,
          uint8_t rightDirPin, uint8_t rightPwmPin);

    void move(Direction direction, uint8_t speedPercent); 
    void move(Direction direction, uint8_t leftSpeedPercent, uint8_t rightSpeedPercent);
    void stop();

private:
    uint8_t leftDirPin;
    uint8_t leftPwmPin;
    uint8_t rightDirPin;
    uint8_t rightPwmPin;
    bool isMoving = false;

    void setDirection(Direction direction);
    void setLeftSpeed(uint8_t speedPercent);   
    void setRightSpeed(uint8_t speedPercent);  
    void kickstart(Direction direction);
};

#endif