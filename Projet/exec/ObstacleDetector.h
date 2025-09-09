/*
 * Classe permettant de detecter les obstacles.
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

#include <avr/io.h>
#include <stdbool.h>
#include "Can.h"
#include "LED.h"
#include "Motor.h"
#include <util/delay.h>
#include "Direction.h"

#ifndef OBSTACLE_DETECTOR_H
#define OBSTACLE_DETECTOR_H

class ObstacleDetector {
public:
    ObstacleDetector(uint8_t pinRead);
    uint8_t read();
    bool isObstaclePresentFront();
    bool isObstaclePresentOnTurn();
   
private:
    Can can;
    uint8_t pinRead = 0;
    uint8_t threshold = 0.25;
    uint8_t voltage = 0;
};


#endif