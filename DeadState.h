#ifndef DEADSTATE_H
#define DEADSTATE_H

#include "CellState.h"

class DeadState : public CellState
{
public:
    bool isAlive() const override {
        return false;
    }
    char toChar() const override {
        return '0';
    }
};

#endif
