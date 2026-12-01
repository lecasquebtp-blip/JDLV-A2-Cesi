#include "GridFileReader.h"
#include "AliveState.h"
#include <fstream>
#include <stdexcept>

Grid GridFileReader::read(const std::string &path) const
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
    Grid grid(width, height);

    // Matrice
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int value = 0;
            if (!(file >> value) || (value != 0 && value != 1))
            {
                throw std::runtime_error("La matrice doit contenir uniquement des 0 et des 1, avec la bonne taille");
            }

            if (value == 1)
            {
                grid.setCellState(x, y, std::unique_ptr<CellState>(new AliveState()));
            }
            // si value == 0, la cellule est deja morte donc rien a faire
        }
    }

    return grid;
}
