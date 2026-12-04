#ifndef VIEW_H
#define VIEW_H

#include <string>
#include "Grid.h"

class View
{
public:
    virtual ~View() {}

    virtual void render(const Grid &grid) = 0; // afficher la grille
    virtual bool isOpen() const = 0; // fenetre ouverte ou nn

    virtual bool isInteractive() const { return false; } // vrai si l'utilisateur peut agir pendant l'execution
    virtual bool popPatternRequest(std::string &, int &, int &) { return false; } // y a t il un motif a poser ? (nom, x, y)
};

#endif

