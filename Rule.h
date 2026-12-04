#ifndef RULE_H
#define RULE_H

#include <memory>
#include "CellState.h"
#include "Grid.h"

class Rule
{
public:
    virtual ~Rule() {}
    virtual std::unique_ptr<CellState> nextState(const Grid &grid, int x, int y) const = 0;
};

#endif
