#ifndef ALIVESTATE_H
#define ALIVESTATE_H

#include "CellState.h"

class AliveState:public CellState {
public:
    bool isAlive() const override {
        return true;
    }
    char toChar() const override {
        return '1';
    }
};

#endif
