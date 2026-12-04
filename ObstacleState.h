#ifndef OBSTACLESTATE_H
#define OBSTACLESTATE_H

#include "CellState.h"

// un obstacle compte comme une cellule morte.
class ObstacleState : public CellState
{
public:
    bool isAlive() const override {
        return false;
    }
    char toChar() const override {
        return '2';
    }
    bool isObstacle() const override {
        return true;
    }
};

#endif
