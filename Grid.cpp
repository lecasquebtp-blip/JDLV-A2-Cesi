#include "Grid.h"
#include <stdexcept>

Grid::Grid(int width, int height, bool toroidal)
{
    this->width = width;
    this->height = height;
    this->toroidal = toroidal;
    cells.resize(height);

    for (int y = 0; y < height; y++)
    {
        cells[y].resize(width);
    }
}

bool Grid::isInBounds(int x, int y) const
{
    bool columnOk = (x >= 0 && x < width);
    bool lineOk = (y >= 0 && y < height);
    return columnOk && lineOk;
}

const Cell &Grid::getCell(int x, int y) const
{
    if (!isInBounds(x, y))
    {
        throw std::out_of_range("getCell : position hors de la grille");
    }
    return cells[y][x];
}

void Grid::setCellState(int x, int y, std::unique_ptr<CellState> state)
{
    if (!isInBounds(x, y))
    {
        throw std::out_of_range("setCellState : position hors de la grille");
    }
    cells[y][x].setState(std::move(state));
}

bool Grid::isAliveAt(int x, int y) const
{
    if (toroidal)
    {
        // on "ressort" de l'autre côté : -1 devient width-1
        x = (x + width) % width;
        y = (y + height) % height;
    }
    return isInBounds(x, y) && cells[y][x].isAlive();
}

int Grid::countAliveNeighbors(int x, int y) const
{
    int count = 0;

    for (int dy = -1; dy <= 1; dy++)
    {
        for (int dx = -1; dx <= 1; dx++)
        {
            bool isSelf = (dx == 0 && dy == 0); // la cellule elle-même n'est pas sa voisine
            if (!isSelf && isAliveAt(x + dx, y + dy))
            {
                count++;
            }
        }
    }

    return count;
}

bool Grid::equals(const Grid &other) const
{
    if (width != other.width || height != other.height)
    {
        return false;
    }

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (!cells[y][x].equals(other.cells[y][x]))
            {
                return false;
            }
        }
    }

    return true;
}
