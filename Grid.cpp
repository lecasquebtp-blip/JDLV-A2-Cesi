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

int Grid::countAliveNeighbors(int x, int y) const
{
    int count = 0;

    for (int ny = y - 1; ny <= y + 1; ny++)
    {
        for (int nx = x - 1; nx <= x + 1; nx++)
        {
            bool isSelf = (nx == x && ny == y);
            if (isSelf)
            {
                continue;
            }

            int cx = nx;
            int cy = ny;
            if (toroidal)
            {
                // on "ressort" de l'autre côté -1 devient width-1
                cx = (nx + width) % width;
                cy = (ny + height) % height;
            }

            if (isInBounds(cx, cy) && cells[cy][cx].isAlive())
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
            bool sameLife = (cells[y][x].isAlive() == other.cells[y][x].isAlive());
            bool sameObstacle = (cells[y][x].isObstacle() == other.cells[y][x].isObstacle());
            if (!sameLife || !sameObstacle)
            {
                return false;
            }
        }
    }

    return true;
}
