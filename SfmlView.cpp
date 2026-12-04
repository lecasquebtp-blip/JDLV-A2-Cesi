#include "SfmlView.h"
#include "Patterns.h"

SfmlView::SfmlView(int gridWidth, int gridHeight, int delayMs)
{
    selected = 0;
    hasRequest = false;
    requestX = 0;
    requestY = 0;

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
#if SFML_VERSION_MAJOR >= 3
    window.create(sf::VideoMode({windowWidth, windowHeight}), "jeu de la vie ");
#else
    window.create(sf::VideoMode(windowWidth, windowHeight), "jeu de la vie ");
#endif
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

bool SfmlView::popPatternRequest(std::string &name, int &x, int &y)
{
    if (!hasRequest)
    {
        return false;
    }
    name = Patterns::names()[selected];
    x = requestX;
    y = requestY;
    hasRequest = false; // la demande est traitee
    return true;
}

void SfmlView::handleEvents()
{
#if SFML_VERSION_MAJOR >= 3
    // SFML 3 : pollEvent renvoie un optional, vide s'il n'y a plus d'evenement
    while (const std::optional<sf::Event> event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
        }
        else if (const auto *key = event->getIf<sf::Event::KeyPressed>())
        {
            if (key->code == sf::Keyboard::Key::Escape)
            {
                window.close();
            }
            else if (key->code == sf::Keyboard::Key::Up)
            {
                setDelay(delayMs - 20);
            }
            else if (key->code == sf::Keyboard::Key::Down)
            {
                setDelay(delayMs + 20);
            }
            else if (key->code >= sf::Keyboard::Key::Num1 && key->code <= sf::Keyboard::Key::Num5)
            {
                // touche 1 = motif 0, touche 2 = motif 1...
                selected = static_cast<int>(key->code) - static_cast<int>(sf::Keyboard::Key::Num1);
            }
        }
        else if (const auto *click = event->getIf<sf::Event::MouseButtonPressed>())
        {
            // pixels -> numero de case
            requestX = click->position.x / cellSize;
            requestY = click->position.y / cellSize;
            hasRequest = true;
        }
    }
#else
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
            else if (event.key.code >= sf::Keyboard::Num1 && event.key.code <= sf::Keyboard::Num5)
            {
                // touche 1 = motif 0, touche 2 = motif 1...
                selected = event.key.code - sf::Keyboard::Num1;
            }
        }
        else if (event.type == sf::Event::MouseButtonPressed)
        {
            // pixels -> numero de case
            requestX = event.mouseButton.x / cellSize;
            requestY = event.mouseButton.y / cellSize;
            hasRequest = true;
        }
    }
#endif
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
            bool alive = grid.getCell(x, y).isAlive();
            bool obstacle = grid.getCell(x, y).isObstacle();
            if (alive || obstacle)
            {
                if (obstacle)
                {
                    square.setFillColor(sf::Color(200, 60, 60)); // obstacle : rouge
                }
                else
                {
                    square.setFillColor(sf::Color::White); // cellule vivante : blanc
                }
                square.setPosition(sf::Vector2f(static_cast<float>(x * cellSize), static_cast<float>(y * cellSize)));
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
