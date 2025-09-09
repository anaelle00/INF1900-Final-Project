/*
 * Fichier permettant le regroupement des constantes.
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

#ifndef CONSTANTS_H
#define CONSTANTS_H

#define MAKERLINE_LEFT         PA0
#define MAKERLINE_CENTERLEFT   PA1
#define MAKERLINE_CENTER       PA2
#define MAKERLINE_CENTERRIGHT  PA3
#define MAKERLINE_RIGHT        PA4

#define OBSTACLE_DETECTOR_PIN  PA7

#define LED_PIN0               PB0
#define LED_PIN1               PB1
#define LED_DDR                DDRB
#define LED_PORT               PORTB

#define BUTTON_PIN             PIND
#define WHITE_BUTTON_PIN       PD3
#define INTERRUPT_BUTTON_PIN   PD2

#define SOUND_PIN0             PB2
#define SOUND_PIN1             PB3

#define MOTOR_LEFT_PWM         PD4
#define MOTOR_RIGHT_PWM        PD5
#define MOTOR_LEFT_DIR         PD6 
#define MOTOR_RIGHT_DIR        PD7  

#define MAIN_SPEED             47
#define MAIN_SPEED_LEFT        47
#define MAIN_SPEED_RIGHT       52
#define TURN_SPEED             47
#define CORRECTION_SPEED       35
#define RECOVERY_SPEED         40

#define LOST_DELAY             1000
#define DEBOUNCE_DELAY         3

#endif