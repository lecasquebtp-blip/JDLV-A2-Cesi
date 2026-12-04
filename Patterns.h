#ifndef PATTERNS_H
#define PATTERNS_H

#include <string>
#include <vector>
#include "Grid.h"

class Patterns
{
public:
    // planeur, clignotant, bloc, crapaud, canon...
    static std::vector<std::string> names();
    static Grid create(const std::string &name, int height, int width, bool toroidal);
    static void place(Grid &grid, const std::string &name, int x, int y); // pose le motif avec son coin haut-gauche en (x, y)
};

#endif
