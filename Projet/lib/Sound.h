/*
 * Classe permettant de faire un son. 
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

#pragma once
#define F_CPU 8000000UL
#include <util/delay.h>

const uint16_t notes[] = {110, 116, 123, 130, 138, 146, 155,164, 174, 
                        185, 196, 207, 220, 233, 246, 261,277, 293, 
                        311, 329, 349, 369, 392, 415, 440, 466, 493, 523,
                        554,587, 622, 659, 698, 739, 783, 830, 880 };

class Sound {
public:
    Sound();
    void playMusic(int index);
    void stopMusic();
};
