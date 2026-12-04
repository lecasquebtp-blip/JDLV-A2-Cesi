#ifndef CELLSTATE_H
#define CELLSTATE_H

class CellState
{
public:
    virtual ~CellState() {}

    virtual bool isAlive() const = 0;
    virtual char toChar() const = 0;
    virtual bool isObstacle() const { return false; } //savoir si la cellule est un obstacle ou non (car diff de si c une cellule normale)
};

#endif
