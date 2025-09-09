#include <util/delay.h>

#include "LineDetector.h"
#include "ObstacleDetector.h"
#include "Motor.h"
#include "Direction.h"
#include "navigation.h"
#include "Constants.h"
#include "ObstacleDetector.h"


void moveForward(LineDetector& detector, Motor& motor)
{
    if (detector.centerActive()) 
        motor.move(Direction::FORWARD, MAIN_SPEED_LEFT, MAIN_SPEED_RIGHT); 
    else if (detector.centerLeftActive()) 
        motor.move(Direction::FORWARD, CORRECTION_SPEED, MAIN_SPEED); 
    else if (detector.centerRightActive()) 
        motor.move(Direction::FORWARD, MAIN_SPEED, CORRECTION_SPEED);
    else 
        motor.move(Direction::FORWARD, MAIN_SPEED_LEFT, MAIN_SPEED_RIGHT);
}

Direction invertDirection(Direction direction)
{
    switch(direction)
    {
        case Direction::RIGHT:
            direction = Direction::LEFT;
            break;
        case Direction::LEFT:
            direction = Direction::RIGHT;
            break;
        case Direction::FORWARD:
            direction = Direction::BACKWARD;
            break;
        case Direction::BACKWARD:
            direction = Direction::FORWARD;
            break;
        case Direction::NONE:
            break;
    }

    return direction;
}

void inertiaDelay(LineDetector& detector, Motor& motor, int delayDuration)
{
    for(int i = 0; i < delayDuration; i++)
    {
        moveForward(detector, motor);
        _delay_ms(1);
    }
}

void adjustOnLine(LineDetector& detector, Motor& motor, Direction direction)
{
    while (!detector.centerActive())
        motor.move(direction, TURN_SPEED);
    
    motor.stop();
}

void turnUntilLine(LineDetector& detector, Motor& motor, Direction direction, uint8_t linesToCross)
{
    uint8_t lineCount = 0;
    bool wasOnLine = true;

    while (detector.centerActive())
        motor.move(direction, TURN_SPEED);

    wasOnLine = false;

    while (lineCount < linesToCross)
    {
        motor.move(direction, TURN_SPEED);

        bool onLine = detector.centerActive();

        if (onLine && !wasOnLine)
            lineCount++;

        wasOnLine = onLine;
    }
    
    motor.stop();

    _delay_ms(200);

    Direction correctionDirection = invertDirection(direction);
    adjustOnLine(detector, motor, correctionDirection);

    _delay_ms(100);
}

bool turnCheckObstacle(LineDetector& detector, ObstacleDetector& obsDetector, Motor& motor, Direction direction)
{
    bool wasOnObstacle = true;
    bool obstacleDetected = false;

    while (obsDetector.isObstaclePresentFront() || detector.centerActive())
        motor.move(direction, TURN_SPEED);

    wasOnObstacle = false;

    while (!detector.centerActive())
    {
        motor.move(direction, TURN_SPEED);
        if(!obstacleDetected && !wasOnObstacle)
            obstacleDetected = obsDetector.isObstaclePresentFront();
    }
    
    motor.stop();

    _delay_ms(200);

    Direction correctionDirection = invertDirection(direction);
    adjustOnLine(detector, motor, correctionDirection);

    _delay_ms(100);

    return obstacleDetected;

}

bool checkFrontObstacle(LineDetector& detector, ObstacleDetector& obsDetector, Motor& motor)
{
    bool obstacleDetected = false;
    const int turnThreshold = 100;
    Direction directions[2] = {Direction::LEFT, Direction::RIGHT};

    for (int i = 0; i < 2; ++i)
    {
        Direction dir = directions[i];
        int turnCounter = 0;
        bool edgeDetected = false;

        while (true)
        {
            motor.move(dir, TURN_SPEED);

            if (!obstacleDetected)
                obstacleDetected = obsDetector.isObstaclePresentFront();

            if ((dir == Direction::LEFT && detector.rightActive()) 
                    || (dir == Direction::RIGHT && detector.leftActive()))
                edgeDetected = true;

            if (edgeDetected){
                _delay_ms(1);
                turnCounter++;
                if (turnCounter >= turnThreshold)
                    break;
            }
        }
    }

    adjustOnLine(detector, motor, detector.lastDirection());

    return obstacleDetected;
}

void followLine(LineDetector& detector, Motor& motor, 
            uint8_t intersectionsToStop)
{
    uint8_t intersectionCount = 0;
    static bool hasCountedIntersection = false;

    while(intersectionCount < intersectionsToStop)
    {
        if(detector.isOnLine())
        {
            hasCountedIntersection = false;
            moveForward(detector, motor);
        }

        if((detector.isIntersectionDetected() 
                    && !hasCountedIntersection) || detector.isLost())
        {
            hasCountedIntersection = true;
            intersectionCount++;
            inertiaDelay(detector, motor, LOST_DELAY);

            if (detector.isLost() && intersectionCount < intersectionsToStop)      
                turnUntilLine(detector, motor, detector.lastDirection(), 1);
        }
        
    }
    
    motor.stop();

}

void followLine(LineDetector& detector, Motor& motor)
{

    while (!detector.isLost() && !detector.fullIntersectionDetected())
    {   
            if (detector.leftActive() && !detector.rightActive())
                motor.move(Direction::FORWARD, 0, TURN_SPEED);
            else if (detector.rightActive() && !detector.leftActive())
                motor.move(Direction::FORWARD, TURN_SPEED, 0);
            else
                moveForward(detector, motor);
    }

    inertiaDelay(detector, motor, LOST_DELAY);

    motor.stop();

}