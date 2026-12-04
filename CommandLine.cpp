#include "CommandLine.h"
#include <cstdlib>
#include <iostream>
#include "Patterns.h"

void CommandLine::printUsage()
{
    std::cout << "Utilisation: ./main <fichier> [mode] [nb_iterations] [delai_ms] [options]\n";
    std::cout << "             ./main --motif <nom> <lignes> <colonnes> [mode] [nb_iterations] [delai_ms] [options]\n";
    std::cout << "Tests unitaires: ./main --test\n";
    std::cout << "  fichier: fichier de l'etat initial (ex : exemples/planeur.txt)\n";
    std::cout << "  mode: console (par defaut) ou graphique\n";
    std::cout << "  nb_iterations: nombre maximum d'iterations (100 par defaut)\n";
    std::cout << "  delai_ms: pause entre deux iterations en mode graphique (100 par defaut)\n";
    std::cout << "Options (bonus):\n";
    std::cout << "  --torique: les bords de la grille se rejoignent\n";
    std::cout << "  --threads <n>: calcule chaque iteration avec n threads (1 par defaut)\n";
    std::cout << "  --motif <nom> <lignes> <colonnes>: part d'un motif au centre d'une grille vide\n";
    std::cout << "    motifs :";
    for (const std::string &name : Patterns::names())
    {
        std::cout << " " << name;
    }
    std::cout << "\nDans un fichier: 0 = morte, 1 = vivante, 2 = obstacle mort, 3 = obstacle vivant.\n";
    std::cout << "En mode graphique: fleches = curseur jaune, touches 1 a 5 = poser un motif, Z = accelerer, S = ralentir, Echap = quitter.\n";
}

bool CommandLine::parsePositive(const std::string &text, int &value)
{
    value = std::atoi(text.c_str()); // renvoie 0 si ce n'est pas un nombre
    return value > 0;
}

bool CommandLine::fail(const std::string &message)
{
    std::cerr << "Erreur: " << message << "\n";
    return false;
}

bool CommandLine::readThreads(int argc, char *argv[], int &i, Options &options)
{
    if (i + 1 >= argc || !parsePositive(argv[i + 1], options.threads))
    {
        return fail("--threads attend un entier positif");
    }
    i++; // on saute la valeur qu'on vient de lire
    return true;
}

bool CommandLine::readMotif(int argc, char *argv[], int &i, Options &options)
{
    if (i + 3 >= argc || !parsePositive(argv[i + 2], options.motifHeight) || !parsePositive(argv[i + 3], options.motifWidth))
    {
        return fail("--motif attend <nom> <lignes> <colonnes>");
    }
    options.motifName = argv[i + 1];
    options.useMotif = true;
    i += 3;
    return true;
}

// separe les options (--torique, --threads, --motif) des arguments normaux
bool CommandLine::readOptions(int argc, char *argv[], Options &options, std::vector<std::string> &args)
{
    for (int i = 1; i < argc; i++)
    {
        std::string arg = argv[i];
        bool ok = true;
        if (arg == "--torique")
        {
            options.toroidal = true;
        }
        else if (arg == "--threads")
        {
            ok = readThreads(argc, argv, i, options);
        }
        else if (arg == "--motif")
        {
            ok = readMotif(argc, argv, i, options);
        }
        else
        {
            args.push_back(arg);
        }
        if (!ok)
        {
            return false;
        }
    }
    return true;
}

bool CommandLine::checkMode(const std::string &mode)
{
    if (mode != "console" && mode != "graphique")
    {
        return fail("mode inconnu '" + mode + "' (console, graphique)");
    }
#ifndef WITH_SFML
    if (mode == "graphique")
    {
        return fail("ce programme a ete compile sans SFML, le mode graphique est indisponible");
    }
#endif
    return true;
}

// fichier, mode, nb_iterations, delai (avec --motif il n'y a pas de fichier)
bool CommandLine::readArguments(const std::vector<std::string> &args, Options &options)
{
    size_t first = 0;
    if (options.useMotif)
    {
        options.path = "motif_" + options.motifName; // sert juste à nommer le dossier de sortie
    }
    else if (args.empty())
    {
        printUsage();
        return false;
    }
    else
    {
        options.path = args[0];
        first = 1;
    }

    if (args.size() > first)
    {
        options.mode = args[first];
    }
    if (args.size() > first + 1 && !parsePositive(args[first + 1], options.maxIterations))
    {
        return fail("le nombre d'iterations doit etre un entier positif");
    }
    if (args.size() > first + 2 && !parsePositive(args[first + 2], options.delayMs))
    {
        return fail("le delai doit etre un entier positif (en ms)");
    }
    return checkMode(options.mode);
}

bool CommandLine::parse(int argc, char *argv[], Options &options)
{
    std::vector<std::string> args; // arguments qui ne sont pas des options
    if (!readOptions(argc, argv, options, args))
    {
        return false;
    }
    return readArguments(args, options);
}
