#include "Patterns.h"
#include <stdexcept>
#include "AliveState.h"

// '1'= cellule vivante '0'= morte
static std::vector<std::string> getShape(const std::string &name)
{
    if (name == "planeur")
    {
        return {"010",
                "001",
                "111"};
    }
    if (name == "clignotant")
    {
        return {"111"};
    }
    if (name == "bloc")
    {
        return {"11",
                "11"};
    }
    if (name == "crapaud")
    {
        return {"0111",
                "1110"};
    }
    if (name == "canon") // canon à planeurs de Gosper : lance un planeur toutes les 30 générations
    {
        return {"000000000000000000000000100000000000",
                "000000000000000000000010100000000000",
                "000000000000110000001100000000000011",
                "000000000001000100001100000000000011",
                "110000000010000010001100000000000000",
                "110000000010001011000010100000000000",
                "000000000010000010000000100000000000",
                "000000000001000100000000000000000000",
                "000000000000110000000000000000000000"};
    }
    throw std::runtime_error("Motif inconnu : " + name + " (motifs : planeur, clignotant, bloc, crapaud, canon)");
}

std::vector<std::string> Patterns::names()
{
    return {"planeur", "clignotant", "bloc", "crapaud", "canon"};
}

Grid Patterns::create(const std::string &name, int height, int width, bool toroidal)
{
    std::vector<std::string> shape = getShape(name);
    int shapeHeight = static_cast<int>(shape.size());
    int shapeWidth = static_cast<int>(shape[0].size());

    if (height < shapeHeight || width < shapeWidth)
    {
        throw std::runtime_error("La grille est trop petite pour ce motif (minimum " + std::to_string(shapeHeight) + " lignes x " + std::to_string(shapeWidth) + " colonnes)");
    }

    Grid grid(width, height, toroidal);

    // mettre au centre
    int offsetY = (height - shapeHeight) / 2;
    int offsetX = (width - shapeWidth) / 2;

    for (int y = 0; y < shapeHeight; y++)
    {
        for (int x = 0; x < shapeWidth; x++)
        {
            if (shape[y][x] == '1')
            {
                grid.setCellState(offsetX + x, offsetY + y, std::unique_ptr<CellState>(new AliveState()));
            }
        }
    }
    return grid;
}

void Patterns::place(Grid &grid, const std::string &name, int x, int y)
{
    std::vector<std::string> shape = getShape(name);

    for (int sy = 0; sy < static_cast<int>(shape.size()); sy++)
    {
        for (int sx = 0; sx < static_cast<int>(shape[sy].size()); sx++)
        {
            int gridX = x + sx;
            int gridY = y + sy;

            // si le motif depasse de la grille, on ignore les cases en dehors
            bool inside = (gridX >= 0 && gridX < grid.getWidth() && gridY >= 0 && gridY < grid.getHeight());
            if (shape[sy][sx] == '1' && inside)
            {
                grid.setCellState(gridX, gridY, std::unique_ptr<CellState>(new AliveState()));
            }
        }
    }
}
