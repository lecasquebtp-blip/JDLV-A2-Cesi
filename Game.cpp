#include "Game.h"
#include <utility>

Game::Game(Grid startGrid, std::unique_ptr<Rule> rule, int maxIterations): grid(std::move(startGrid)), nextGrid(grid.getWidth(), grid.getHeight()), rule(std::move(rule))
{
    this->view = nullptr;
    this->writer = nullptr;
    this->iteration = 0;
    this->maxIterations = maxIterations;
    this->stable = false;
}

void Game::step()
{
    for (int y = 0; y < grid.getHeight(); y++)
    {
        for (int x = 0; x < grid.getWidth(); x++)
        {
            nextGrid.setCellState(x, y, rule->nextState(grid, x, y));
        }
    }

    stable = grid.equals(nextGrid); // grilles identiques : plus rien ne bouge
    std::swap(grid, nextGrid); // on remplace la grille actuelle par celle de la génération suivante
    iteration++;
}

bool Game::evolueEncore() const
{
    if (view != nullptr && !view->isOpen())
    {
        return false; // si fenetre fermee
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

void Game::run()
{
    output();

    while (evolueEncore())
    {
        step();
        output();
    }
}
