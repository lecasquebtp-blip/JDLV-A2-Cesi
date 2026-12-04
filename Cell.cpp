#include "Cell.h"
#include "AliveState.h"
#include "DeadState.h"

Cell::Cell() : state(new DeadState())
{
}

Cell::Cell(bool alive)
{
    if (alive)
        state.reset(new AliveState());
    else
        state.reset(new DeadState());
}

bool Cell::isAlive() const
{
    return state->isAlive();
}

bool Cell::isObstacle() const
{
    return state->isObstacle();
}

bool Cell::equals(const Cell &other) const
{
    bool sameLife = (isAlive() == other.isAlive());
    bool sameObstacle = (isObstacle() == other.isObstacle());
    return sameLife && sameObstacle;
}

const CellState &Cell::getState() const
{
    return *state;
}

void Cell::setState(std::unique_ptr<CellState> newState)
{
    state = std::move(newState);
}
