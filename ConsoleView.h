#ifndef CONSOLEVIEW_H
#define CONSOLEVIEW_H

#include "View.h"

// Affiche la grille en texte: #= cellule vivante, .=morte, X= obstacle mort, O= obstacle vivant
class ConsoleView : public View
{
private:
    char charOf(const Cell &cell) const; // caractere a afficher pour une cellule

public:
    void render(const Grid &grid) override;
    bool isOpen() const override { return true; }
};

#endif
