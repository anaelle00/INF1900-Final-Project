#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "Interruptions.h"

Interruptions::Interruptions() {
    cli();
    EIMSK |= (1 << INT0);
    EICRA |= (1 << ISC00);
    EIMSK |= (1 << INT1); 
    EICRA |= (1 << ISC10); 
    sei();
}