#ifndef VIEW_H
#define VIEW_H

#include "Grid.h"

class View
{
public:
    virtual ~View() {}

    virtual void render(const Grid &grid) = 0; // afficher la grille
    virtual bool isOpen() const = 0; // fenetre ouverte ou nn
};

#endif

