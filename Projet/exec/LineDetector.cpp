#include <util/delay.h>
#include "Constants.h"

#include "LineDetector.h"
#include "Direction.h"

LineDetector::LineDetector(uint8_t leftPin, uint8_t centerLeftPin, uint8_t centerPin,
                           uint8_t centerRightPin, uint8_t rightPin)
    : leftPin(leftPin), centerLeftPin(centerLeftPin), centerPin(centerPin),
      centerRightPin(centerRightPin), rightPin(rightPin), lastDirection_(Direction::NONE)
{
    DDRA &= ~((1 << leftPin) | (1 << centerLeftPin) | (1 << centerPin)
              | (1 << centerRightPin) | (1 << rightPin));
}

bool LineDetector::readPin(uint8_t pin) {

    const uint8_t debounceThreshold = DEBOUNCE_DELAY;
    uint8_t stableCount = 0;
    bool lastState = PINA & (1 << pin);

    for (int i = 0; i < debounceThreshold; i++) {
        bool currentState = PINA & (1 << pin);
        
        if (currentState == lastState) {
            stableCount++;
        } else {
            stableCount = 0;
        }

        lastState = currentState;

        if (stableCount >= debounceThreshold) {
            return currentState;
        }

    }

    return lastState;
}

void LineDetector::updateLastDirection() {
    if (readPin(leftPin))
        lastDirection_ = Direction::LEFT;
    else if (readPin(rightPin))
        lastDirection_ = Direction::RIGHT;
}

bool LineDetector::leftActive() {
    updateLastDirection();
    return readPin(leftPin);
}

bool LineDetector::centerLeftActive() {
    updateLastDirection();
    return readPin(centerLeftPin);
}

bool LineDetector::centerActive() {
    updateLastDirection();
    return readPin(centerPin);
}

bool LineDetector::centerRightActive() {
    updateLastDirection();
    return readPin(centerRightPin);
}

bool LineDetector::rightActive() {
    updateLastDirection();
    return readPin(rightPin);
}

bool LineDetector::isLost() {
    return !(leftActive() || centerLeftActive() || centerActive()
             || centerRightActive() || rightActive());
}

bool LineDetector::isIntersectionDetected() {
    return (leftActive() && centerLeftActive() && centerActive()) || 
               (rightActive() && centerRightActive() && centerActive());
    }

bool LineDetector::isOnLine() {
    return (centerActive() || centerLeftActive() || centerRightActive());
}

bool LineDetector::fullIntersectionDetected() {
    return (leftActive() && centerLeftActive() && centerActive()
             && centerRightActive() && rightActive());
}

Direction LineDetector::lastDirection() const {
    return lastDirection_;
}
