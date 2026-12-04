#ifndef CELL_H
#define CELL_H

#include <memory>
#include "CellState.h"

class Cell
{
private:
    std::unique_ptr<CellState> state;

public:
    Cell(); // cellule morte de base
    explicit Cell(bool alive); // true : vivante false : morte

    bool isAlive() const;
    bool isObstacle() const;
    bool equals(const Cell &other) const; // meme etat (vivante ou non, obstacle ou non)
    const CellState &getState() const;
    void setState(std::unique_ptr<CellState> newState);
};

#endif
