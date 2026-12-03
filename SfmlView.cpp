#include "SfmlView.h"

SfmlView::SfmlView(int gridWidth, int gridHeight, int delayMs)
{
    //800 pixels largeu max:
    //on choisit la taille des cellules en fonction de la taille de la grille
    int biggestSide = gridWidth;
    if (gridHeight > biggestSide)
    {
        biggestSide = gridHeight;
    }
    cellSize = 800 / biggestSide;
    if (cellSize < 2)
    {
        cellSize = 2;
    }
    if (cellSize > 20)
    {
        cellSize = 20;
    }

    setDelay(delayMs);

    unsigned int windowWidth = static_cast<unsigned int>(gridWidth * cellSize);
    unsigned int windowHeight = static_cast<unsigned int>(gridHeight * cellSize);
    window.create(sf::VideoMode(windowWidth, windowHeight), "jeu de la vie ");
}

void SfmlView::setDelay(int ms)
{
    if (ms < 10)
    {
        ms = 10;
    }
    delayMs = ms;
}

bool SfmlView::isOpen() const
{
    return window.isOpen();
}

void SfmlView::handleEvents()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            window.close();
        }
        else if (event.type == sf::Event::KeyPressed)
        {
            if (event.key.code == sf::Keyboard::Escape)
            {
                window.close();
            }
            else if (event.key.code == sf::Keyboard::Up)
            {
                setDelay(delayMs - 20);
            }
            else if (event.key.code == sf::Keyboard::Down)
            {
                setDelay(delayMs + 20);
            }
        }
    }
}

void SfmlView::render(const Grid &grid)
{
    handleEvents();
    if (!window.isOpen())
    {
        return;
    }

    window.clear(sf::Color::Black);
    sf::RectangleShape square(sf::Vector2f(cellSize - 1.0f, cellSize - 1.0f));
    square.setFillColor(sf::Color::White);

    for (int y = 0; y < grid.getHeight(); y++)
    {
        for (int x = 0; x < grid.getWidth(); x++)
        {
            if (grid.getCell(x, y).isAlive())
            {
                square.setPosition(static_cast<float>(x * cellSize), static_cast<float>(y * cellSize));
                window.draw(square);
            }
        }
    }

    window.display();
    sf::sleep(sf::milliseconds(delayMs)); // pause entre deux itérations
}

void SfmlView::waitUntilClosed(const Grid &grid)
{
    while (window.isOpen())
    {
        render(grid);
    }
}
