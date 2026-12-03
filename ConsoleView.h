#ifndef CONSOLEVIEW_H
#define CONSOLEVIEW_H

#include "View.h"

// Affiche la grille en texte: #= cellule vivante, .=morte
class ConsoleView : public View
{
public:
    void render(const Grid &grid) override;
    bool isOpen() const override { return true; }
};

#endif
