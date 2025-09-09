// Noms : Lily-Rose Arès, Charlotte Capistran-Champoux
// Anaelle Mathé et Hana Taha
// Travail : Projet final 
// Section # : 3
// Équipe # : 6174

// Description du programme : 
// Ce programme permet à un robot de naviguer de manière autonome sur un parcours. 
// Deux boutons sont utilisés pour sélectionner les directions aux points B et C. 
// Le robot suit ensuite l’itinéraire en tenant compte des choix effectués et des obstacles,
// tout en indiquant son état à l’aide de sons et de DELs. 
// Par la suite, il entre dans une section de la maison simulant une boucle qu’il doit parcourir,
// puis il continue vers une grille où il doit choisir un chemin tout en esquivant les obstacles.
// Le robot peut commencer le parcours à deux endroits différents et il sait reconnaitre s'il
// est au point A ou J et choisir la bonne manière de faire le parcours selon son point de départ.


// Identification du matériel :
// - Les DELs sont connectées aux broches PB0 (negatif) et PB1 (positif).
// - Les roues sont contrôlées par les broches PD4(gauche) et PD5(droite) pour le PWM,
//   et par PD6(gauche) et PD7(droite) pour la direction.
// - Le bouton d'interruption est connecté à la broche PD2.
// - Le deuxième bouton (blanc) est connecté à la broche PD3.
// - Le son est contrôlé par les broches PB2 et PB3.
// - Le capteur de ligne est connecté aux broches PA0 (gauche), PA1 (centre-gauche),
//   PA2 (centre), PA3 (centre-droit), et PA4 (droite).
// - Le capteur d'obstacle est connecté à la broche PA7.


//Table des etats : 
// +-------------------+--------------+--------+
// | État présent      | État suivant | Entrée |
// +-------------------+--------------+--------+
// | WAIT_BEFORE_START | FOLLOW_PATH  | -      |
// | FOLLOW_PATH       | POINT_B      | 'A'    |
// | FOLLOW_PATH       | GRID_KLM     | 'J'    |
// | POINT_B           | POINT_C      | -      |
// | POINT_C           | LOOP         | -      |
// | LOOP              | GRID_KLM     | 'A'    |
// | LOOP              | END          | 'J'    |
// | GRID_KLM          | GRID_NOP     | -      |
// | GRID_NOP          | END          | 'A'    |
// | GRID_NOP          | POINT_B      | 'J'    |
// | END               |              | -      |
// +-------------------+--------------+--------+

#include "LineDetector.h"
#include "ObstacleDetector.h"
#include "stateMachine.h"
#include "LED.h"
#include "Motor.h"
#include "navigation.h"
#include "Constants.h"
#include "Sound.h"
#include "Button.h"

#include <avr/io.h>
#include <util/delay.h>


int main() {
    
    LineDetector lineDetector(MAKERLINE_LEFT, MAKERLINE_CENTERLEFT, MAKERLINE_CENTER, MAKERLINE_CENTERRIGHT, MAKERLINE_RIGHT);
    Motor motor(MOTOR_LEFT_DIR, MOTOR_LEFT_PWM, MOTOR_RIGHT_DIR, MOTOR_RIGHT_PWM);
    LED led(LED_DDR, LED_PORT, LED_PIN0, LED_PIN1);
    ObstacleDetector obstacleDetector(OBSTACLE_DETECTOR_PIN);
    Sound sound;
    Button buttonWhite(&PIND, WHITE_BUTTON_PIN, true);
    Button buttonInterrupt(&PIND, INTERRUPT_BUTTON_PIN, false);
    Interruptions interruptions;

    StateMachine sm(lineDetector, motor, obstacleDetector, led, 
                   sound, buttonWhite, buttonInterrupt);

    
    while (true) {
        sm.update();
    }

    return 0;
}