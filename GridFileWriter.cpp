#include "GridFileWriter.h"
#include <filesystem>
#include <fstream>
#include <stdexcept>

GridFileWriter::GridFileWriter(const std::string &inputPath)
{
    std::string name = std::filesystem::path(inputPath).stem().string();
    outputDir = name + "_out";
    createOutputDir();
}

void GridFileWriter::createOutputDir() const
{
    std::filesystem::create_directories(outputDir);
}

void GridFileWriter::write(const Grid &grid, int iteration) const
{
    std::string fileName = outputDir + "/iteration_" + std::to_string(iteration) + ".txt";
    std::ofstream file(fileName);
    if (!file.is_open())
    {
        throw std::runtime_error("Impossible d'ecrire le fichier : " + fileName);
    }

    // on refait le meme format que le fichier d'entrée
    file << grid.getHeight() << " " << grid.getWidth() << "\n";
    for (int y = 0; y < grid.getHeight(); y++)
    {
        for (int x = 0; x < grid.getWidth(); x++)
        {
            if (x > 0) // mettre un espace entre les cellules sauf la premiere
            {
                file << " ";
            }
            file << grid.getCell(x, y).getState().toChar();
        }
        file << "\n";
    }
}
