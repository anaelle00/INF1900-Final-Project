#include "Usart.h"

Usart::Usart() 
{
    initializeUsart();
}

void Usart::initializeUsart()
{
    UBRR0H = 0;
    UBRR0L = 0xCF;
    
    UCSR0B = (1 << TXEN0) | (1 << RXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void Usart::transmitUsart(uint8_t data)
{
    while (!(UCSR0A & (1 << UDRE0)));
    
    UDR0 = data;
}

void Usart::print(char character)
{
    transmitUsart(static_cast<uint8_t>(character));
}

void Usart::print(const char* text)
{
    for (size_t index = 0; text[index] != '\0'; index++) {
        print(text[index]);
    }
}

 uint8_t Usart::receiveUsart()
 {
    while ( !(UCSR0A & (1<<RXC0)) );
    return UDR0;
 }