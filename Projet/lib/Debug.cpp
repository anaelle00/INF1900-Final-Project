#define F_CPU 8000000UL
#include "Debug.h"
#include <util/delay.h>

constexpr uint8_t DEBUG_DELAY_MS = 50;

void sendDebugMessage(const char* message) {
    Usart debugger;
    debugger.print(message);
    _delay_ms(DEBUG_DELAY_MS);
}