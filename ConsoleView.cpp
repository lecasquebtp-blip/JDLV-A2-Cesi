#include "ConsoleView.h"
#include <iostream>

void ConsoleView::render(const Grid &grid)
{
    for (int y = 0; y < grid.getHeight(); y++)
    {
        for (int x = 0; x < grid.getWidth(); x++)
        {
            if (grid.getCell(x, y).isAlive())
            {
                std::cout << '#';
            }
            else if (grid.getCell(x, y).isObstacle())
            {
                std::cout << 'X';
            }
            else
            {
                std::cout << '.';
            }
        }
        std::cout << "\n";
    }
    std::cout << "\n"; // ligne vide entre 2 passes
}
