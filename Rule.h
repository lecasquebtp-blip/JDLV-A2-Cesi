#ifndef RULE_H
#define RULE_H

#include <memory>
#include "CellState.h"
#include "Grid.h"

// Une règle décide de l'état d'une cellule à l'itération suivante.
// Classe abstraite : on pourra ajouter d'autres règles (ex : autre automate)
// sans modifier Game ni Grid.
class Rule
{
public:
    virtual ~Rule() {}

    // Regarde la cellule (x, y) dans la grille actuelle et retourne son NOUVEL état.
    // La grille n'est pas modifiée : on la lit seulement (const).
    virtual std::unique_ptr<CellState> nextState(const Grid &grid, int x, int y) const = 0;
};

#endif
