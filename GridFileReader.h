#ifndef GRIDFILEREADER_H
#define GRIDFILEREADER_H

#include <string>
#include "Grid.h"

// Lit le fichier d'entrée
class GridFileReader
{
public:
    Grid read(const std::string &path, bool toroidal = false) const;
};

#endif
