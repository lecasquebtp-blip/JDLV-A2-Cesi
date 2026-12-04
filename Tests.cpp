#include "Tests.h"
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "AliveState.h"
#include "ObstacleState.h"
#include "Patterns.h"
#include "ConwayRule.h"
#include "Game.h"

// '1' = vivante, '2' = obstacle mort, '3' = obstacle vivant, le reste = morte
static std::unique_ptr<CellState> stateFromChar(char c)
{
    if (c == '1')
    {
        return std::unique_ptr<CellState>(new AliveState());
    }
    if (c == '2')
    {
        return std::unique_ptr<CellState>(new ObstacleState(false));
    }
    if (c == '3')
    {
        return std::unique_ptr<CellState>(new ObstacleState(true));
    }
    return nullptr; // cellule morte : rien à faire
}

static Grid makeGrid(const std::vector<std::string> &lines, bool toroidal = false)
{
    int height = static_cast<int>(lines.size());
    int width = static_cast<int>(lines[0].size());
    Grid grid(width, height, toroidal);

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            std::unique_ptr<CellState> state = stateFromChar(lines[y][x]);
            if (state != nullptr)
            {
                grid.setCellState(x, y, std::move(state));
            }
        }
    }
    return grid;
}

// Game prend la grille de départ pour lui : on lui donne une copie
static Grid copyGrid(const Grid &source)
{
    Grid copy(source.getWidth(), source.getHeight(), source.isToroidal());
    for (int y = 0; y < source.getHeight(); y++)
    {
        for (int x = 0; x < source.getWidth(); x++)
        {
            const Cell &cell = source.getCell(x, y);
            if (cell.isObstacle())
            {
                copy.setCellState(x, y, std::unique_ptr<CellState>(new ObstacleState(cell.isAlive())));
            }
            else if (cell.isAlive())
            {
                copy.setCellState(x, y, std::unique_ptr<CellState>(new AliveState()));
            }
        }
    }
    return copy;
}

bool testGame(const Grid &startGrid, const Grid &expectedGrid, int iterations, int threads)
{
    Game game(copyGrid(startGrid), std::unique_ptr<Rule>(new ConwayRule()), iterations);
    game.setThreadCount(threads);
    game.run();

    return game.getGrid().equals(expectedGrid);
}

// retourne 0 (réussi) ou 1 (raté)
static int report(const std::string &name, bool passed)
{
    if (passed)
    {
        std::cout << "[OK]    " << name << "\n";
        return 0;
    }
    std::cout << "[ECHEC] " << name << "\n";
    return 1;
}

// règles de base du jeu de la vie
static int testRules()
{
    int failures = 0;
    Grid horizontalBlinker = makeGrid({"00000", "00000", "01110", "00000", "00000"});
    Grid verticalBlinker = makeGrid({"00000", "00100", "00100", "00100", "00000"});
    Grid block = makeGrid({"0000", "0110", "0110", "0000"});
    Grid alone = makeGrid({"000", "010", "000"});
    Grid empty = makeGrid({"000", "000", "000"});
    Grid glider = makeGrid({"010000", "001000", "111000", "000000", "000000", "000000"});
    Grid gliderAfter4 = makeGrid({"000000", "001000", "000100", "011100", "000000", "000000"});

    failures += report("clignotant : 1 iteration -> vertical", testGame(horizontalBlinker, verticalBlinker, 1));
    failures += report("clignotant : 2 iterations -> horizontal", testGame(horizontalBlinker, horizontalBlinker, 2));
    failures += report("bloc : stable apres 10 iterations", testGame(block, block, 10));
    failures += report("cellule seule : meurt en 1 iteration", testGame(alone, empty, 1));
    failures += report("grille vide : reste vide", testGame(empty, empty, 5));
    failures += report("planeur : decale apres 4 iterations", testGame(glider, gliderAfter4, 4));
    // le test doit détecter une erreur : avec une mauvaise grille attendue, il répond false
    failures += report("le test detecte une mauvaise grille attendue", !testGame(horizontalBlinker, horizontalBlinker, 1));
    return failures;
}

// bonus : grille torique et calcul avec plusieurs threads
static int testTorusAndThreads()
{
    int failures = 0;
    Grid torus = makeGrid({"00000", "00000", "11001", "00000", "00000"}, true);
    Grid torusNext = makeGrid({"00000", "10000", "10000", "10000", "00000"}, true);
    Grid flat = makeGrid({"00000", "00000", "11001", "00000", "00000"}, false);
    Grid flatNext = makeGrid({"00000", "00000", "00000", "00000", "00000"}, false);
    Grid glider = makeGrid({"010000", "001000", "111000", "000000", "000000", "000000"});
    Grid gliderAfter4 = makeGrid({"000000", "001000", "000100", "011100", "000000", "000000"});

    failures += report("torique : le clignotant traverse le bord", testGame(torus, torusNext, 1));
    failures += report("non torique : les bords ne se rejoignent pas", testGame(flat, flatNext, 1));
    failures += report("threads : 3 threads donnent le meme resultat", testGame(glider, gliderAfter4, 4, 3));
    return failures;
}

// bonus : obstacles (ils ne changent jamais, vivants ou morts)
static int testObstacles()
{
    int failures = 0;
    Grid dead = makeGrid({"01110", "00000", "00200", "00000", "00000"});
    Grid deadNext = makeGrid({"00100", "00100", "00200", "00000", "00000"});
    Grid alive = makeGrid({"00000", "00000", "01310", "00000", "00000"});
    Grid aliveNext = makeGrid({"00000", "00100", "00300", "00100", "00000"});

    failures += report("obstacle mort : reste en place, compte comme morte", testGame(dead, deadNext, 1));
    failures += report("obstacle vivant : reste en place, compte comme vivante", testGame(alive, aliveNext, 1));
    return failures;
}

// bonus : motifs prédéfinis
static int testPatterns()
{
    int failures = 0;
    Grid block = Patterns::create("bloc", 6, 6, false);
    failures += report("motif : le bloc au centre est stable", testGame(block, block, 5));

    Grid placed(5, 5);
    Patterns::place(placed, "bloc", 1, 1); // un bloc en (1, 1) dans une grille vide
    failures += report("motif : bloc pose en (1, 1)", placed.equals(makeGrid({"00000", "01100", "01100", "00000", "00000"})));

    Grid edge(3, 3);
    Patterns::place(edge, "bloc", 2, 2); // le motif dépasse de la grille : pas de plantage
    failures += report("motif : bloc au bord, les cases dehors sont ignorees", edge.equals(makeGrid({"000", "000", "001"})));

    bool unknownRejected = false;
    try
    {
        Patterns::create("nimporte", 10, 10, false);
    }
    catch (const std::exception &)
    {
        unknownRejected = true;
    }
    failures += report("motif : un nom inconnu est refuse", unknownRejected);
    return failures;
}

int runAllTests()
{
    int failures = testRules() + testTorusAndThreads() + testObstacles() + testPatterns();

    if (failures == 0)
    {
        std::cout << "Tous les tests sont reussis.\n";
    }
    else
    {
        std::cout << failures << " test(s) rate(s).\n";
    }
    return failures;
}
