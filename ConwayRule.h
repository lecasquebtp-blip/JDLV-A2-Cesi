#ifndef CONWAYRULE_H
#define CONWAYRULE_H

#include "Rule.h"

class ConwayRule : public Rule
{
public:
    std::unique_ptr<CellState> nextState(const Grid &grid, int x, int y) const override;
};

#endif
