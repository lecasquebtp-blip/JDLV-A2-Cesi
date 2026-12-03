#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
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

void printUsage()
{
    std::cout << "Utilisation: ./main <fichier> [mode] [nb_iterations] [delai_ms] [options]\n ./main --motif <nom> <lignes> <colonnes> [mode] [nb_iterations] [delai_ms] [options]\n";
    std::cout << "Tests unitaires: ./main --test\n";
    std::cout << "  fichier: fichier de l'etat initial (ex : exemples/planeur.txt)\n";
    std::cout << "  mode: console (par defaut) ou graphique\n";
    std::cout << "  nb_iterations: nombre maximum d'iterations (100 par defaut)\n";
    std::cout << "  delai_ms: pause entre deux iterations en mode graphique (100 par defaut)\n";
    std::cout << "Options (bonus):\n";
    std::cout << "  --torique pour les bords de la grille se rejoignent\n";
    std::cout << "  --threads <n> calcule chaque iteration avec n threads (1 par defaut)\n";
    std::cout << "  --motif <nom> <lignes> <colonnes> part d'un motif au centre d'une grille vide\n";
    std::cout << "                    motifs :";
    for (const std::string &name : Patterns::names())
    {
        std::cout << " " << name;
    }
    std::cout << "\n";
    std::cout << "Dans un fichier, 0 = morte, 1 = vivante, 2 = obstacle.\n";
}

// Convertit un texte en entier positif
bool parsePositive(const std::string &text, int &value)
{
    value = std::atoi(text.c_str()); // renvoie 0 si ce n'est pas un nombre
    return value > 0;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printUsage();
        return 1;
    }
    if (std::string(argv[1]) == "--test")
    {
        int failures = runAllTests();
        if (failures == 0)
        {
            return 0;
        }
        return 1;
    }
    bool toroidal = false;
    int threads = 1;
    bool useMotif = false;
    std::string motifName;
    int motifHeight = 0;
    int motifWidth = 0;
    std::vector<std::string> args; // fichier, mode, nb_iterations, delai

    for (int i = 1; i < argc; i++)
    {
        std::string arg = argv[i];
        if (arg == "--torique")
        {
            toroidal = true;
        }
        else if (arg == "--threads")
        {
            if (i + 1 >= argc || !parsePositive(argv[i + 1], threads))
            {
                std::cerr << "Erreur: --threads attend un entier positif\n";
                return 1;
            }
            i++;
        }
        else if (arg == "--motif")
        {
            if (i + 3 >= argc || !parsePositive(argv[i + 2], motifHeight) || !parsePositive(argv[i + 3], motifWidth))
            {
                std::cerr << "Erreur: --motif attend <nom> <lignes> <colonnes>\n";
                return 1;
            }
            motifName = argv[i + 1];
            useMotif = true;
            i += 3;
        }
        else
        {
            args.push_back(arg);
        }
    }

    // Avec --motif il n'y a pas de fichier
    size_t first = 0;
    std::string path;
    if (useMotif)
    {
        path = "motif_" + motifName; // sert juste à nommer le dossier de sortie
    }
    else
    {
        if (args.empty())
        {
            printUsage();
            return 1;
        }
        path = args[0];
        first = 1;
    }

    std::string mode = "console";
    int maxIterations = 100;
    int delayMs = 100;

    if (args.size() > first)
    {
        mode = args[first];
    }
    if (args.size() > first + 1 && !parsePositive(args[first + 1], maxIterations))
    {
        std::cerr << "Erreur: le nombre d'iterations doit etre un entier positif\n";
        return 1;
    }
    if (args.size() > first + 2 && !parsePositive(args[first + 2], delayMs))
    {
        std::cerr << "Erreur: le delai doit etre un entier positif (en ms)\n";
        return 1;
    }

    if (mode != "console" && mode != "graphique")
    {
        std::cerr << "Erreur: mode inconnu '" << mode << "'(console, graphique)\n";
        return 1;
    }

#ifndef WITH_SFML
    if (mode == "graphique")
    {
        std::cerr << "Erreur: ce programme a ete compile sans SFML, le mode graphique est indisponible\n";
        return 1;
    }
#endif
    try
    {
        GridFileReader reader;
        Grid startGrid(1, 1);
        if (useMotif)
        {
            startGrid = Patterns::create(motifName, motifHeight, motifWidth, toroidal);
        }
        else
        {
            startGrid = reader.read(path, toroidal);
        }

        Game game(std::move(startGrid), std::unique_ptr<Rule>(new ConwayRule()), maxIterations);
        game.setThreadCount(threads);

        GridFileWriter writer(path); // écrit une grille par itération
        game.setWriter(&writer);

        if (mode == "console")
        {
            ConsoleView view; // affiche chaque itération dans le terminal
            game.setView(&view);
            game.run();

            std::cout << "Termine apres " << game.getIteration() << " iterations. ";
            std::cout << "Resultats dans le dossier " << writer.getOutputDir() << "\n";
        }
#ifdef WITH_SFML
        else
        {
            SfmlView view(game.getGrid().getWidth(), game.getGrid().getHeight(), delayMs);
            game.setView(&view);
            game.run();

            std::cout << "Termine apres " << game.getIteration() << " iteration(s). ";
            std::cout << "Resultats dans le dossier " << writer.getOutputDir() << "\n";

            view.waitUntilClosed(game.getGrid()); // la fenetre reste ouverte jusqu'a sa fermeture
        }
#endif
    }
    catch (const std::exception &error)
    {
        std::cerr << "Erreur: " << error.what() << "\n";
        return 1;
    }

    return 0;
}
