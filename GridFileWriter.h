#ifndef GRIDFILEWRITER_H
#define GRIDFILEWRITER_H

#include <string>
#include "Grid.h"

class GridFileWriter
{
private:
    std::string outputDir;

    void createOutputDir() const;

public:
    explicit GridFileWriter(const std::string &inputPath);
    const std::string &getOutputDir() const { return outputDir; }
    void write(const Grid &grid, int iteration) const;
};

#endif
