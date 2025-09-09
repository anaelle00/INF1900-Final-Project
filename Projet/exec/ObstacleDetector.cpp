#include "ObstacleDetector.h"


ObstacleDetector::ObstacleDetector(uint8_t pinRead): 
    pinRead(pinRead)
{
    DDRC &= ~(pinRead);
}

uint8_t ObstacleDetector::read()
{
    uint16_t reading = can.lecture(pinRead);
    voltage = (reading / 1023.0) * 5.0;
    return voltage;
}

bool ObstacleDetector::isObstaclePresentFront()
{
    return read() > threshold;
}