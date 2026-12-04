#ifndef COMMANDLINE_H
#define COMMANDLINE_H

#include <string>
#include <vector>

// Tout ce que l'utilisateur peut choisir en lancant le programme
struct Options
{
    std::string path; // fichier de depart (ou motif_<nom> si on part d'un motif)
    std::string mode = "console"; // console ou graphique
    int maxIterations = 100;
    int delayMs = 100; // pause entre deux iterations (mode graphique)
    int threads = 1; // bonus : nombre de threads
    bool toroidal = false; // bonus : bords qui se rejoignent
    bool useMotif = false; // bonus : on part d'un motif au lieu d'un fichier
    std::string motifName;
    int motifHeight = 0;
    int motifWidth = 0;
};

// Lit les arguments de la ligne de commande
class CommandLine
{
private:
    static bool parsePositive(const std::string &text, int &value); // entier strictement positif ?
    static bool fail(const std::string &message); // affiche l'erreur, retourne false
    static bool readThreads(int argc, char *argv[], int &i, Options &options);
    static bool readMotif(int argc, char *argv[], int &i, Options &options);
    static bool readOptions(int argc, char *argv[], Options &options, std::vector<std::string> &args);
    static bool readArguments(const std::vector<std::string> &args, Options &options);
    static bool checkMode(const std::string &mode);

public:
    static void printUsage();

    // retourne false (apres avoir affiche l'erreur) si les arguments sont invalides
    static bool parse(int argc, char *argv[], Options &options);
};

#endif
