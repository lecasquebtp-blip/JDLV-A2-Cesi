#ifndef GRIDFILEREADER_H
#define GRIDFILEREADER_H

#include <fstream>
#include <memory>
#include <string>
#include "Grid.h"

// Lit le fichier d'entrée
class GridFileReader
{
private:
    void readSize(std::ifstream &file, int &height, int &width) const; // 1ere ligne : lignes puis colonnes
    void fillGrid(std::ifstream &file, Grid &grid) const; // lit la matrice
    std::unique_ptr<CellState> createState(int value) const; // 0 morte, 1 vivante, 2 obstacle mort, 3 obstacle vivant

public:
    // toroidal = true : les bords de la grille se rejoignent (bonus)
    Grid read(const std::string &path, bool toroidal = false) const;
};

#endif
