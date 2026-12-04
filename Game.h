#ifndef GAME_H
#define GAME_H

#include <memory>
#include "Grid.h"
#include "Rule.h"
#include "View.h"
#include "GridFileWriter.h"

class Game
{
private:
    Grid grid; // génération actuelle
    Grid nextGrid; // génération suivante
    std::unique_ptr<Rule> rule;

    View *view; // nul si pas d'affichage graphique
    GridFileWriter *writer; //nul si pas d'écriture dans des fichiers

    int iteration; // nombre d'itérations actuel
    int maxIterations; // nombre d'itérations max
    bool stable; // vrai si grille ne bouge plus, sinon faux

    int threadCount; //nombre de threads pour calculer une itération

    void output() const;
    void handlePatternRequest(); // pose le motif demande par l'utilisateur (clic)
    void computeRows(int startY, int endY); // calcule une bande de lignes de nextGrid
    void computeWithThreads(int count); // repartit les lignes sur count threads
    void computeNextGrid(); // remplit nextGrid (avec ou sans threads)

public:
    Game(Grid startGrid, std::unique_ptr<Rule> rule, int maxIterations);
    void setView(View *newView) { view = newView; }
    void setWriter(GridFileWriter *newWriter) { writer = newWriter; }
    void setThreadCount(int count);

    void step(); // calcul d'une itération
    bool evolueEncore() const; // ca evolue encore ?
    void run(); // lance toutes les itérations

    const Grid &getGrid() const { return grid; }
    int getIteration() const { return iteration; }
};

#endif
