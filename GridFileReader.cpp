#include "GridFileReader.h"
#include "AliveState.h"
#include "DeadState.h"
#include "ObstacleState.h"
#include <stdexcept>

void GridFileReader::readSize(std::ifstream &file, int &height, int &width) const
{
    if (!(file >> height >> width))
    {
        throw std::runtime_error("La premiere ligne doit contenir deux entiers (lignes, colonnes)");
    }
    if (height <= 0 || width <= 0)
    {
        throw std::runtime_error("La taille de la grille doit etre strictement positive");
    }
}

std::unique_ptr<CellState> GridFileReader::createState(int value) const
{
    if (value == 1)
    {
        return std::unique_ptr<CellState>(new AliveState());
    }
    if (value == 2)
    {
        return std::unique_ptr<CellState>(new ObstacleState(false));
    }
    if (value == 3)
    {
        return std::unique_ptr<CellState>(new ObstacleState(true));
    }
    return std::unique_ptr<CellState>(new DeadState());
}

void GridFileReader::fillGrid(std::ifstream &file, Grid &grid) const
{
    for (int y = 0; y < grid.getHeight(); y++)
    {
        for (int x = 0; x < grid.getWidth(); x++)
        {
            int value = 0;
            if (!(file >> value) || value < 0 || value > 3)
            {
                throw std::runtime_error("La matrice doit contenir uniquement des 0, 1 (vivante), 2 (obstacle mort) ou 3 (obstacle vivant), avec la bonne taille");
            }
            grid.setCellState(x, y, createState(value));
        }
    }
}

Grid GridFileReader::read(const std::string &path, bool toroidal) const
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        throw std::runtime_error("Impossible d'ouvrir le fichier: " + path);
    }

    int height = 0;
    int width = 0;
    readSize(file, height, width);

    //Grid attend (largeur, hauteur) donc colonnes puis lignes
    Grid grid(width, height, toroidal);
    fillGrid(file, grid);
    return grid;
}
