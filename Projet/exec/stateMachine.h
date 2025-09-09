/*
 * Classe permettant d'efectuer le parcours complet.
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

#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include <avr/io.h>
#include "LED.h"
#include "Button.h"
#include "ObstacleDetector.h"
#include "LineDetector.h"
#include "Motor.h"
#include "Sound.h"
#include "Direction.h"
#include "Interruptions.h"
#include "navigation.h"
#include <util/delay.h>

enum class State {
    WAIT_BEFORE_START,
    FOLLOW_PATH,
    POINT_B,
    POINT_C,
    LOOP,
    GRID_KLM,
    GRID_NOP,
    END
};

class StateMachine {
public:
    StateMachine(LineDetector& ld, Motor& m, ObstacleDetector& od, LED& l, Sound& s, 
        Button& bw, Button& bi);
    void update();
    void processINT0();
    void processINT1();

private:
    State currentState = State::WAIT_BEFORE_START;
    char scenario;
    volatile Direction directionPointB = Direction::NONE;
    volatile Direction directionPointC = Direction::NONE;
    volatile uint8_t gCountButtonPressed = 0;

    LineDetector& lineDetector;
    Motor& motor;
    ObstacleDetector& obstacleDetector;
    LED& led;
    Sound& sound;
    Button& buttonWhite;
    Button& buttonInterrupt;

    void handleDirectionSelection();
    void selectionScenario();
    void handlePointB();
    void handlePointC();
    void handleLoop();
    void handleGridKLM();
    void handleGridNOP();
    void end();
};

extern "C" {
    void INT0_vect(void) __attribute__ ((signal));
    void INT1_vect(void) __attribute__ ((signal));
}

#endif