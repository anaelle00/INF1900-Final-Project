/*
 * Classe permettant la gestion de l'USART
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

#ifndef USART_H
#define USART_H

#include <avr/io.h>
#include <stdint.h>
#include <stddef.h>

class Usart {
public:
    Usart();
    void print(char character);
    void print(const char* text);
    void initializeUsart();
    void transmitUsart(uint8_t data);
    uint8_t receiveUsart();
};

#endif
