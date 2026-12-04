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

static Grid makeGrid(const std::vector<std::string> &lines, bool toroidal = false)
{
    int height = static_cast<int>(lines.size());
    int width = static_cast<int>(lines[0].size());
    Grid grid(width, height, toroidal);

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (lines[y][x] == '1')
            {
                grid.setCellState(x, y, std::unique_ptr<CellState>(new AliveState()));
            }
            else if (lines[y][x] == '2')
            {
                grid.setCellState(x, y, std::unique_ptr<CellState>(new ObstacleState()));
            }
        }
    }
    return grid;
}

bool testGame(const Grid &startGrid, const Grid &expectedGrid, int iterations, int threads)
{
    // On refait une grille identique, car Game prend la grille de départ pour lui
    Grid copy(startGrid.getWidth(), startGrid.getHeight(), startGrid.isToroidal());
    for (int y = 0; y < startGrid.getHeight(); y++)
    {
        for (int x = 0; x < startGrid.getWidth(); x++)
        {
            if (startGrid.getCell(x, y).isAlive())
            {
                copy.setCellState(x, y, std::unique_ptr<CellState>(new AliveState()));
            }
            else if (startGrid.getCell(x, y).isObstacle())
            {
                copy.setCellState(x, y, std::unique_ptr<CellState>(new ObstacleState()));
            }
        }
    }

    Game game(std::move(copy), std::unique_ptr<Rule>(new ConwayRule()), iterations);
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

int runAllTests()
{
    int failures = 0;

    Grid horizontalBlinker = makeGrid({"00000", "00000", "01110", "00000", "00000"});
    Grid verticalBlinker = makeGrid({"00000", "00100", "00100", "00100", "00000"});

    // Le clignotant alterne entre deux formes
    failures += report("clignotant : 1 iteration -> vertical", testGame(horizontalBlinker, verticalBlinker, 1));
    failures += report("clignotant : 2 iterations -> horizontal", testGame(horizontalBlinker, horizontalBlinker, 2));

    // Le bloc ne bouge jamais
    Grid block = makeGrid({"0000", "0110", "0110", "0000"});
    failures += report("bloc : stable apres 10 iterations", testGame(block, block, 10));

    // Une cellule seule meurt
    Grid alone = makeGrid({"000", "010", "000"});
    Grid empty = makeGrid({"000", "000", "000"});
    failures += report("cellule seule : meurt en 1 iteration", testGame(alone, empty, 1));

    // Une grille vide reste vide
    failures += report("grille vide : reste vide", testGame(empty, empty, 5));

    // Le planeur se déplace d'une case en diagonale toutes les 4 itérations
    Grid glider = makeGrid({"010000", "001000", "111000", "000000", "000000", "000000"});
    Grid gliderAfter4 = makeGrid({"000000", "001000", "000100", "011100", "000000", "000000"});
    failures += report("planeur : decale apres 4 iterations", testGame(glider, gliderAfter4, 4));

    // On vérifie aussi que le test détecte une erreur : avec une mauvaise grille attendue, il doit répondre false
    failures += report("le test detecte une mauvaise grille attendue", !testGame(horizontalBlinker, horizontalBlinker, 1));

    // ---- Bonus ----

    // Grille torique : un clignotant sur le bord ressort de l'autre côté
    Grid torusBlinker = makeGrid({"00000", "00000", "11001", "00000", "00000"}, true);
    Grid torusBlinkerNext = makeGrid({"00000", "10000", "10000", "10000", "00000"}, true);
    failures += report("torique : le clignotant traverse le bord", testGame(torusBlinker, torusBlinkerNext, 1));

    // Même départ sans torique : les cellules du bord ne se voient pas
    Grid flatBlinker = makeGrid({"00000", "00000", "11001", "00000", "00000"}, false);
    Grid flatBlinkerNext = makeGrid({"00000", "00000", "00000", "00000", "00000"}, false);
    failures += report("non torique : les bords ne se rejoignent pas", testGame(flatBlinker, flatBlinkerNext, 1));

    // Obstacle : il ne bouge pas et compte comme une cellule morte
    Grid withObstacle = makeGrid({"01110", "00000", "00200", "00000", "00000"});
    Grid withObstacleNext = makeGrid({"00100", "00100", "00200", "00000", "00000"});
    failures += report("obstacle : reste en place, compte comme morte", testGame(withObstacle, withObstacleNext, 1));

    // Threads : le résultat doit être identique à celui d'un seul thread (planeur, 4 iterations, 3 threads)
    failures += report("threads : 3 threads donnent le meme resultat", testGame(glider, gliderAfter4, 4, 3));

    // Motifs prédéfinis
    Grid block2 = Patterns::create("bloc", 6, 6, false);
    failures += report("motif : le bloc au centre est stable", testGame(block2, block2, 5));
    // poser un motif a un endroit precis : un bloc en (1, 1) dans une grille vide
    Grid placed(5, 5);
    Patterns::place(placed, "bloc", 1, 1);
    Grid placedExpected = makeGrid({"00000", "01100", "01100", "00000", "00000"});
    failures += report("motif : bloc pose en (1, 1)", placed.equals(placedExpected));

    // un motif qui depasse de la grille ne doit pas planter
    Grid edge(3, 3);
    Patterns::place(edge, "bloc", 2, 2);
    Grid edgeExpected = makeGrid({"000", "000", "001"});
    failures += report("motif : bloc au bord, les cases dehors sont ignorees", edge.equals(edgeExpected));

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
