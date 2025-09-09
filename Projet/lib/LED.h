/*
 * Classe permettant le controle des LED. 
 * Offre la possibilité d’allumer la LED en rouge, de l'allumer en vert ou de l’éteindre.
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

 #ifndef LED_H
 #define LED_H
 
 #include <avr/io.h>
 
 enum class LEDColor {
     OFF,
     RED,
     GREEN
 };
 
 class LED {
 public:
     LED(volatile uint8_t& ddr, volatile uint8_t& port, uint8_t pin0, uint8_t pin1);
     ~LED();
 
     void setGreen();
     void setRed();
     void turnOff();
     void setColor(LEDColor color);
     void flash(LEDColor color1, LEDColor color2, uint16_t frequencyHz, uint16_t durationMs);
 
 private:
     volatile uint8_t& ddr;
     volatile uint8_t& port;
     uint8_t pin0;
     uint8_t pin1;
 };
 
 #endif
 