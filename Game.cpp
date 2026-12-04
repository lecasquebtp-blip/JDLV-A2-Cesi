#include "Game.h"
#include "Patterns.h"
#include <algorithm>
#include <thread>
#include <utility>
#include <vector>

Game::Game(Grid startGrid, std::unique_ptr<Rule> rule, int maxIterations): grid(std::move(startGrid)), nextGrid(grid.getWidth(), grid.getHeight(), grid.isToroidal()), rule(std::move(rule))
{
    this->threadCount = 1;
    this->view = nullptr;
    this->writer = nullptr;
    this->iteration = 0;
    this->maxIterations = maxIterations;
    this->stable = false;
}

void Game::setThreadCount(int count)
{
    if (count < 1)
    {
        count = 1;
    }
    threadCount = count;
}

void Game::computeRows(int startY, int endY)
{
    for (int y = startY; y < endY; y++)
    {
        for (int x = 0; x < grid.getWidth(); x++)
        {
            nextGrid.setCellState(x, y, rule->nextState(grid, x, y));
        }
    }
}

void Game::computeWithThreads(int count)
{
    // on coupe la grille en bandes de lignes, un thread par bande
    std::vector<std::thread> threads;
    int rowsPerThread = grid.getHeight() / count;
    int rest = grid.getHeight() % count; // les premiers threads prennent une ligne de plus
    int startY = 0;

    for (int i = 0; i < count; i++)
    {
        int endY = startY + rowsPerThread;
        if (i < rest)
        {
            endY++;
        }
        threads.push_back(std::thread(&Game::computeRows, this, startY, endY));
        startY = endY;
    }

    for (std::thread &t : threads)
    {
        t.join(); // on attend que tous aient fini avant de continuer
    }
}

void Game::computeNextGrid()
{
    int count = std::min(threadCount, grid.getHeight()); // pas plus de threads que de lignes
    if (count <= 1)
    {
        computeRows(0, grid.getHeight());
    }
    else
    {
        computeWithThreads(count);
    }
}

void Game::step()
{
    computeNextGrid();

    stable = grid.equals(nextGrid); // grilles identiques: plus rien ne bouge
    std::swap(grid, nextGrid); // on remplace la grille actuelle par celle de la génération suivante
    iteration++;
}

bool Game::evolueEncore() const
{
    if (view != nullptr && !view->isOpen())
    {
        return false; // si fenetre fermee
    }
    if (view != nullptr && view->isInteractive())
    {
        return iteration < maxIterations; // meme si stable, l'utilisateur peut encore poser des motifs
    }
    return !stable && iteration < maxIterations;
}

void Game::output() const
{
    if (writer != nullptr)
    {
        writer->write(grid, iteration);
    }
    if (view != nullptr)
    {
        view->render(grid);
    }
}

void Game::handlePatternRequest()
{
    if (view == nullptr)
    {
        return;
    }

    std::string name;
    int x = 0;
    int y = 0;
    if (view->popPatternRequest(name, x, y))
    {
        Patterns::place(grid, name, x, y);
    }
}

void Game::run()
{
    output();

    while (evolueEncore())
    {
        step();
        output();
        handlePatternRequest();
    }
}
