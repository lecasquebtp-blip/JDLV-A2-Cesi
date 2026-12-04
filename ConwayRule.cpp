#include "ConwayRule.h"
#include "AliveState.h"
#include "DeadState.h"
#include "ObstacleState.h"

std::unique_ptr<CellState> ConwayRule::nextState(const Grid &grid, int x, int y) const
{
    if (grid.getCell(x, y).isObstacle())
    {
        // un obstacle ne change jamais : on garde son etat (vivant ou mort)
        return std::unique_ptr<CellState>(new ObstacleState(grid.getCell(x, y).isAlive()));
    }

    bool isAlive = grid.getCell(x, y).isAlive();
    int neighbors = grid.countAliveNeighbors(x, y);

    bool willBeAlive = false;

    if (isAlive)
    {
        if (neighbors == 2 || neighbors == 3)
        {
            willBeAlive = true;
        }
    }
    else
    {
        if (neighbors == 3)
        {
            willBeAlive = true;
        }
    }

    if (willBeAlive)
    {
        return std::unique_ptr<CellState>(new AliveState());
    }
    return std::unique_ptr<CellState>(new DeadState());
}
