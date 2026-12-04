#include "ConsoleView.h"
#include <iostream>

char ConsoleView::charOf(const Cell &cell) const
{
    if (cell.isObstacle())
    {
        if (cell.isAlive())
        {
            return 'O'; // obstacle vivant
        }
        return 'X'; // obstacle mort
    }
    if (cell.isAlive())
    {
        return '#';
    }
    return '.';
}

void ConsoleView::render(const Grid &grid)
{
    for (int y = 0; y < grid.getHeight(); y++)
    {
        for (int x = 0; x < grid.getWidth(); x++)
        {
            std::cout << charOf(grid.getCell(x, y));
        }
        std::cout << "\n";
    }
    std::cout << "\n"; // ligne vide entre 2 passes
}
