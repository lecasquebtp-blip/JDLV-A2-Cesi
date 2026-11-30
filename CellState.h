#ifndef CELLSTATE_H
#define CELLSTATE_H

class CellState
{
public:
    virtual ~CellState() {}

    virtual bool isAlive() const = 0;
    virtual char toChar() const = 0;
};

#endif
