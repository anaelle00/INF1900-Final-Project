/*
 * Classe permettant de determiner les directions possibles du robot.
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

#ifndef NAVIGATION_H
#define NAVIGATION_H

#include "LineDetector.h"
#include "Motor.h"
#include "Direction.h"
#include "ObstacleDetector.h"

void moveForward(LineDetector& detector, Motor& motor);
Direction invertDirection(Direction direction);
void adjustOnLine(LineDetector& detector, Motor& motor, Direction direction);
void inertiaDelay(LineDetector& detector, Motor& motor, int delayDuration);
void turnUntilLine(LineDetector& detector, Motor& motor, Direction direction, uint8_t linesToCross);
bool turnCheckObstacle(LineDetector& detector, ObstacleDetector& obsDetector, Motor& motor, Direction direction);
bool checkFrontObstacle(LineDetector& detector, ObstacleDetector& obsDetector, Motor& motor);
void followLine(LineDetector& detector, Motor& motor, uint8_t intersectionsToStop);
void followLine(LineDetector& detector, Motor& motor);

#endif