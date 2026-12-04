#include "GridFileReader.h"
#include "AliveState.h"
#include "ObstacleState.h"
#include <fstream>
#include <stdexcept>

Grid GridFileReader::read(const std::string &path, bool toroidal) const
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        throw std::runtime_error("Impossible d'ouvrir le fichier: " + path);
    }
    int height = 0;
    int width = 0;
    if (!(file >> height >> width))
    {
        throw std::runtime_error("La premiere ligne doit contenir deux entiers (lignes, colonnes)");
    }
    if (height <= 0 || width <= 0)
    {
        throw std::runtime_error("La taille de la grille doit etre strictement positive");
    }

    //Grid attend (largeur, hauteur) donc colonnes puis lignes
    Grid grid(width, height, toroidal);

    // Matrice
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int value = 0;
            if (!(file >> value) || value < 0 || value > 2)
            {
                throw std::runtime_error("La matrice doit contenir uniquement des 0, 1 (vivante) ou 2 (obstacle), avec la bonne taille");
            }

            if (value == 1)
            {
                grid.setCellState(x, y, std::unique_ptr<CellState>(new AliveState()));
            }
            else if (value == 2)
            {
                grid.setCellState(x, y, std::unique_ptr<CellState>(new ObstacleState()));
            }
            // si value == 0, la cellule est deja morte donc rien a faire
        }
    }

    return grid;
}
