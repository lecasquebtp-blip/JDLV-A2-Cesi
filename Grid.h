#ifndef GRID_H
#define GRID_H

#include <memory>
#include <vector>
#include "Cell.h"
#include "CellState.h"

// x = colonne y = ligne.
class Grid
{
private:
    int width; // nombre de colonnes
    int height; // nombre de lignes
    bool toroidal;
    std::vector<std::vector<Cell>> cells; // cells[y][x]: ligne y, colonne x

    bool isInBounds(int x, int y) const; // position dans la grille ??
    bool isAliveAt(int x, int y) const; // cellule vivante en (x, y) ? gere aussi le mode torique

public:
    Grid(int width, int height, bool toroidal = false); // grille avec toutes les cellules mortes

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    bool isToroidal() const { return toroidal; }

    const Cell &getCell(int x, int y) const;
    void setCellState(int x, int y, std::unique_ptr<CellState> state);

    int countAliveNeighbors(int x, int y) const; // voisines vivantes parmi les 8 autour de la celulle
    bool equals(const Grid &other) const; // grilles identiques ?
};

#endif
