/*
 * Classe permettant l'affichage de messages de débogage via USART
 * sur le microcontrôleur ATMega16 de Atmel.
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

#include "Usart.h"

void sendDebugMessage(const char* message);

#ifdef DEBUG
  
# define DEBUG_PRINT(msg) sendDebugMessage(msg)  

#else
    
# define DEBUG_PRINT(msg) do {} while (0)  

#endif

