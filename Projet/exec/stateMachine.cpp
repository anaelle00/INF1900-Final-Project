#include "stateMachine.h"
#include "Constants.h"

static StateMachine* instance = nullptr;

StateMachine::StateMachine(LineDetector& ld, Motor& m, ObstacleDetector& od, 
                         LED& l, Sound& s, Button& bw, Button& bi)
    : lineDetector(ld), motor(m), obstacleDetector(od), 
      led(l), sound(s), buttonWhite(bw), buttonInterrupt(bi) {
    instance = this;
}

void StateMachine::processINT0()
{
    buttonInterrupt.debounce();
    if (buttonInterrupt.isPressed()) 
    {
        led.setGreen();
        if (directionPointB == Direction::NONE)
        {
            directionPointB = Direction::RIGHT;  
        } 
        else if (directionPointC == Direction::NONE)
        {
            directionPointC = Direction::RIGHT;
        }
    } 
    while (buttonInterrupt.isPressed()) {}
    led.turnOff();
    gCountButtonPressed++;
}

void StateMachine::processINT1()
{ 
     buttonWhite.debounce();
    if (buttonWhite.isPressed()) 
    {
        led.setRed();
        if (directionPointB == Direction::NONE) 
        {
            directionPointB = Direction::LEFT;
        } 
        else if (directionPointC == Direction::NONE) 
        {
            directionPointC = Direction::LEFT;
        }
    } 
    while (buttonWhite.isPressed()) {}
    led.turnOff();
    gCountButtonPressed++;
}

void INT0_vect(void)
{
    if (instance) {
        instance->processINT0();
    }
    EIFR |= (1 << INTF0);
}

void INT1_vect(void)
{
    if (instance) {
        instance->processINT1();
    }
    EIFR |= (1 << INTF1);
}

void StateMachine::handleDirectionSelection()
{
    directionPointB = Direction::NONE;
    directionPointC = Direction::NONE;

    while (!(gCountButtonPressed >= 2)) {
        currentState = State::FOLLOW_PATH;
    }
}


void StateMachine::selectionScenario()
{
    _delay_ms(2000);

    followLine(lineDetector, motor);

    if (lineDetector.isLost()) {
        scenario = 'A';
        currentState = State::POINT_B;
    } else {
        scenario = 'J';
        currentState = State::GRID_KLM;
    }
}

void StateMachine::handlePointB()
{
    _delay_ms(500);              
    sound.playMusic(55); 
    _delay_ms(1000);
    sound.stopMusic();

    turnUntilLine(lineDetector, motor, directionPointB,1);

    followLine(lineDetector, motor);
    if (lineDetector.isLost()) {
        currentState = State::POINT_C;
    } 
}

void StateMachine::handlePointC() 
{
    _delay_ms(500);                
    sound.playMusic(55); 
    _delay_ms(1000);
    sound.stopMusic();

    turnUntilLine(lineDetector, motor, directionPointC,1);
    
    followLine(lineDetector, motor);
    turnUntilLine(lineDetector, motor, invertDirection(directionPointC),1);
    
    currentState = State::LOOP;
}


void StateMachine::handleLoop() 
{
    followLine(lineDetector, motor);

    turnUntilLine(lineDetector, motor, Direction::RIGHT, 1);
    followLine(lineDetector, motor, 2); 

    turnUntilLine(lineDetector, motor, Direction::RIGHT, 1); 
    followLine(lineDetector, motor, 1); 

   
    turnUntilLine(lineDetector, motor, Direction::RIGHT, 1);
    if (obstacleDetector.isObstaclePresentFront())
    { 
        led.flash(LEDColor::RED, LEDColor::OFF, 4, 2000);
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 1); 
        followLine(lineDetector, motor, 1); 
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 1); 
        followLine(lineDetector, motor, 1); 
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 1); 
        followLine(lineDetector, motor, 2); 
    }
    else 
    {
        led.flash(LEDColor::GREEN, LEDColor::OFF, 4, 2000);
        followLine(lineDetector, motor, 3); 
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 1);
        followLine(lineDetector, motor, 2); 
    }

    if (scenario == 'J')
    {
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 1);
        currentState = State::END;
    }
    else 
    {
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 1); 
        followLine(lineDetector, motor);
        currentState = State::GRID_KLM;
    }
}

void StateMachine::handleGridKLM() 
{
    _delay_ms(500);

    moveForward(lineDetector, motor);
    _delay_ms(650);
    motor.stop();

    bool obstacleL = checkFrontObstacle(lineDetector, obstacleDetector, motor); 

    if (!obstacleL) 
    { 
        motor.stop();
        _delay_ms(1000);
        led.flash(LEDColor::GREEN, LEDColor::OFF, 4, 2000);
        followLine (lineDetector, motor, 2); 
        return;
    }
    
    _delay_ms(500);

    bool obstacleK = turnCheckObstacle(lineDetector, obstacleDetector, motor, Direction::RIGHT);

    if (obstacleK) 
    { 
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 2);
        followLine(lineDetector, motor, 1);
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 1); 
        
        motor.stop();
        _delay_ms(500);
        led.flash(LEDColor::GREEN, LEDColor::OFF, 4, 2000);

        followLine(lineDetector, motor, 2); 
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 1);
        followLine(lineDetector, motor, 1);
        turnUntilLine(lineDetector, motor, Direction::LEFT, 1); 
        return;
    
    } 
    else 
    { 
        followLine(lineDetector, motor, 1);
        turnUntilLine(lineDetector, motor, Direction::LEFT, 1); 

        motor.stop();
        _delay_ms(500);
        led.flash(LEDColor::GREEN, LEDColor::OFF, 4, 2000);

        followLine(lineDetector, motor, 2);
        turnUntilLine(lineDetector, motor, Direction::LEFT, 1);
        followLine(lineDetector, motor, 1);
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 1); 
        return;
    }
}

void StateMachine::handleGridNOP() 
{
    bool obstacleO = checkFrontObstacle(lineDetector, obstacleDetector, motor); 
    
    if (!obstacleO) 
    { 
        _delay_ms(500);
        led.flash(LEDColor::GREEN, LEDColor::OFF, 4, 2000);

        followLine (lineDetector, motor, 2); 
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 1);
        followLine(lineDetector, motor, 2); 
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 1);
        return;
    }
    
    _delay_ms(500);

    bool obstacleN = turnCheckObstacle(lineDetector, obstacleDetector, motor, Direction::RIGHT); 


    if (obstacleN) 
    { 
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 2);
        followLine(lineDetector, motor, 1); 
        turnUntilLine(lineDetector, motor,Direction::RIGHT, 1); 
        
        motor.stop();
        _delay_ms(500);
        led.flash(LEDColor::GREEN, LEDColor::OFF, 4, 2000);

        followLine(lineDetector, motor, 5); 
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 1);
    
    } 
    else 
    { 
        followLine(lineDetector, motor, 1);
        turnUntilLine(lineDetector, motor, Direction::LEFT, 1); 
        
        motor.stop();
        _delay_ms(500);
        led.flash(LEDColor::GREEN, LEDColor::OFF, 4, 2000);

        followLine(lineDetector, motor, 2); 
        
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 1);
        followLine(lineDetector, motor, 1);
        turnUntilLine(lineDetector, motor, Direction::RIGHT, 1);
    }
}

void StateMachine::end()
{
    motor.stop();
    led.flash(LEDColor::GREEN, LEDColor::RED, 2, 3000); 
    led.turnOff();
}

void StateMachine::update() 
{
    switch (currentState) 
    {
        case State::WAIT_BEFORE_START:
            handleDirectionSelection();
            break;
        case State::FOLLOW_PATH:
            selectionScenario();
            break;
        case State::POINT_B:
            handlePointB();
            break;
        case State::POINT_C:
            handlePointC();
            break;
        case State::LOOP:
            handleLoop();
            break;
        case State::GRID_KLM:
            handleGridKLM();
            currentState = State::GRID_NOP;
            break;
        case State::GRID_NOP:
            handleGridNOP();
            if (scenario == 'A') 
            {
                currentState = State::END;
            } 
            else 
            {
                followLine(lineDetector, motor);
                currentState = State::POINT_B;
            }
            break;
        case State::END:
            end();
            break;
        default:
            break;
    }
}