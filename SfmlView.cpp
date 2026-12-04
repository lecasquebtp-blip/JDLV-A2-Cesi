#include "SfmlView.h"
#include <algorithm>
#include "Patterns.h"

SfmlView::SfmlView(int gridWidth, int gridHeight, int delayMs)
{
    selected = 0;
    hasRequest = false;
    requestX = 0;
    requestY = 0;
    columns = gridWidth;
    rows = gridHeight;
    cursorX = gridWidth / 2; // le curseur commence au milieu
    cursorY = gridHeight / 2;

    setDelay(delayMs);
    cellSize = chooseCellSize(gridWidth, gridHeight);
    createWindow(gridWidth, gridHeight);
}

int SfmlView::chooseCellSize(int gridWidth, int gridHeight) const
{
    // 800 pixels max : on choisit la taille des cellules en fonction de la taille de la grille
    int biggestSide = gridWidth;
    if (gridHeight > biggestSide)
    {
        biggestSide = gridHeight;
    }

    int size = 800 / biggestSide;
    if (size < 2)
    {
        return 2;
    }
    if (size > 20)
    {
        return 20;
    }
    return size;
}

void SfmlView::createWindow(int gridWidth, int gridHeight)
{
    unsigned int windowWidth = static_cast<unsigned int>(gridWidth * cellSize);
    unsigned int windowHeight = static_cast<unsigned int>(gridHeight * cellSize);
#if SFML_VERSION_MAJOR >= 3
    window.create(sf::VideoMode({windowWidth, windowHeight}), "jeu de la vie");
#else
    window.create(sf::VideoMode(windowWidth, windowHeight), "jeu de la vie");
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

void SfmlView::requestPattern(int index)
{
    if (index >= static_cast<int>(Patterns::names().size()))
    {
        return; // pas de motif pour cette touche
    }
    selected = index;
    requestX = cursorX;
    requestY = cursorY;
    hasRequest = true;
}

void SfmlView::moveCursor(int dx, int dy)
{
    cursorX = std::min(std::max(cursorX + dx, 0), columns - 1);
    cursorY = std::min(std::max(cursorY + dy, 0), rows - 1);
}

void SfmlView::handleKey(sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Key::Escape)
    {
        window.close();
    }
    else if (key == sf::Keyboard::Key::Up || key == sf::Keyboard::Key::Down)
    {
        moveCursor(0, key == sf::Keyboard::Key::Up ? -1 : 1);
    }
    else if (key == sf::Keyboard::Key::Left || key == sf::Keyboard::Key::Right)
    {
        moveCursor(key == sf::Keyboard::Key::Left ? -1 : 1, 0);
    }
    else if (key == sf::Keyboard::Key::Z) // Z = accelerer
    {
        setDelay(delayMs - 20);
    }
    else if (key == sf::Keyboard::Key::S) // S = ralentir
    {
        setDelay(delayMs + 20);
    }
    else if (key >= sf::Keyboard::Key::Num1 && key <= sf::Keyboard::Key::Num5)
    {
        // touche 1 = motif 0, touche 2 = motif 1...
        requestPattern(static_cast<int>(key) - static_cast<int>(sf::Keyboard::Key::Num1));
    }
}

#if SFML_VERSION_MAJOR >= 3
// numero du motif d'apres la touche physique (marche aussi en AZERTY), -1 si ce n'est pas une touche de motif
int SfmlView::patternIndexOf(sf::Keyboard::Scancode scancode) const
{
    int first = static_cast<int>(sf::Keyboard::Scancode::Num1);
    int index = static_cast<int>(scancode) - first;
    return (index >= 0 && index < 5) ? index : -1;
}

void SfmlView::handleEvents()
{
    // SFML 3 : pollEvent renvoie un optional, vide s'il n'y a plus d'evenement
    while (const std::optional<sf::Event> event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
        }
        else if (const auto *key = event->getIf<sf::Event::KeyPressed>())
        {
            int index = patternIndexOf(key->scancode);
            if (index >= 0)
            {
                requestPattern(index);
            }
            else
            {
                handleKey(key->code);
            }
        }
    }
}
#else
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
            handleKey(event.key.code);
        }
    }
}
#endif

sf::Color SfmlView::colorOf(const Cell &cell) const
{
    if (cell.isObstacle() && cell.isAlive())
    {
        return sf::Color(255, 90, 90); // obstacle vivant : rouge clair
    }
    if (cell.isObstacle())
    {
        return sf::Color(130, 40, 40); // obstacle mort : rouge sombre
    }
    return sf::Color::White; // cellule vivante
}

void SfmlView::drawGrid(const Grid &grid)
{
    sf::RectangleShape square(sf::Vector2f(cellSize - 1.0f, cellSize - 1.0f));

    for (int y = 0; y < grid.getHeight(); y++)
    {
        for (int x = 0; x < grid.getWidth(); x++)
        {
            const Cell &cell = grid.getCell(x, y);
            if (cell.isAlive() || cell.isObstacle()) // les cellules mortes restent noires
            {
                square.setFillColor(colorOf(cell));
                square.setPosition(sf::Vector2f(static_cast<float>(x * cellSize), static_cast<float>(y * cellSize)));
                window.draw(square);
            }
        }
    }
}

// petit carre jaune vide : c'est la case ou le motif sera pose
void SfmlView::drawCursor()
{
    sf::RectangleShape frame(sf::Vector2f(cellSize - 2.0f, cellSize - 2.0f));
    frame.setFillColor(sf::Color::Transparent);
    frame.setOutlineColor(sf::Color::Yellow);
    frame.setOutlineThickness(1.0f);
    frame.setPosition(sf::Vector2f(static_cast<float>(cursorX * cellSize + 1), static_cast<float>(cursorY * cellSize + 1)));
    window.draw(frame);
}

void SfmlView::render(const Grid &grid)
{
    handleEvents();
    if (!window.isOpen())
    {
        return;
    }

    window.clear(sf::Color::Black);
    drawGrid(grid);
    drawCursor();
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
