#ifndef TESTS_H
#define TESTS_H

#include "Grid.h"

// Test unitaire : part de startGrid, fait "iterations" itérations (règles de Conway)
// et vérifie que la grille obtenue est bien expectedGrid.
// Retourne true si le test réussit, false sinon.
bool testGame(const Grid &startGrid, const Grid &expectedGrid, int iterations, int threads = 1);

// Lance tous les tests et affiche le résultat de chacun.
// Retourne le nombre de tests ratés (0 = tout est bon).
int runAllTests();

#endif
