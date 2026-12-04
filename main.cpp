#include <iostream>
#include <memory>
#include <string>
#include "CommandLine.h"
#include "ConsoleView.h"
#include "ConwayRule.h"
#include "Game.h"
#include "GridFileReader.h"
#include "GridFileWriter.h"
#include "Patterns.h"
#include "Tests.h"

#ifdef WITH_SFML
#include "SfmlView.h"
#endif

// grille de départ : lue dans un fichier, ou construite à partir d'un motif
static Grid createStartGrid(const Options &options)
{
    if (options.useMotif)
    {
        return Patterns::create(options.motifName, options.motifHeight, options.motifWidth, options.toroidal);
    }
    GridFileReader reader;
    return reader.read(options.path, options.toroidal);
}

static void printResult(const Game &game, const GridFileWriter &writer)
{
    std::cout << "Termine apres " << game.getIteration() << " iteration(s). ";
    std::cout << "Resultats dans le dossier " << writer.getOutputDir() << "\n";
}

static void runConsole(Game &game, const GridFileWriter &writer)
{
    ConsoleView view; // affiche chaque itération dans le terminal
    game.setView(&view);
    game.run();
    printResult(game, writer);
}

#ifdef WITH_SFML
static void runGraphic(Game &game, const GridFileWriter &writer, int delayMs)
{
    SfmlView view(game.getGrid().getWidth(), game.getGrid().getHeight(), delayMs);
    game.setView(&view);
    game.run();
    printResult(game, writer);
    view.waitUntilClosed(game.getGrid()); // la fenetre reste ouverte jusqu'a sa fermeture
}
#endif

static void runGame(const Options &options)
{
    Game game(createStartGrid(options), std::unique_ptr<Rule>(new ConwayRule()), options.maxIterations);
    game.setThreadCount(options.threads);

    GridFileWriter writer(options.path); // écrit une grille par itération
    game.setWriter(&writer);

    if (options.mode == "console")
    {
        runConsole(game, writer);
    }
#ifdef WITH_SFML
    else
    {
        runGraphic(game, writer, options.delayMs);
    }
#endif
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        CommandLine::printUsage();
        return 1;
    }
    if (std::string(argv[1]) == "--test")
    {
        return runAllTests() == 0 ? 0 : 1;
    }

    Options options;
    if (!CommandLine::parse(argc, argv, options))
    {
        return 1;
    }

    try
    {
        runGame(options);
    }
    catch (const std::exception &error)
    {
        std::cerr << "Erreur: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
