#ifndef OBSTACLESTATE_H
#define OBSTACLESTATE_H

#include "CellState.h"

// un obstacle ne change jamais, mais il peut etre vivant ou mort.
// Vivant : il compte comme voisine vivante pour les autres cellules.
class ObstacleState : public CellState
{
private:
    bool alive; // etat fixe de l'obstacle

public:
    explicit ObstacleState(bool alive = false) : alive(alive) {}

    bool isAlive() const override {
        return alive;
    }
    char toChar() const override {
        if (alive)
        {
            return '3'; // obstacle vivant
        }
        return '2'; // obstacle mort
    }
    bool isObstacle() const override {
        return true;
    }
};

#endif
