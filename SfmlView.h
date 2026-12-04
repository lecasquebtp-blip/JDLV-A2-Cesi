#ifndef SFMLVIEW_H
#define SFMLVIEW_H

#include <optional>
#include <SFML/Graphics.hpp>
#include "View.h"

class SfmlView : public View
{
private:
    sf::RenderWindow window;
    int cellSize; // taille d'une cellule en pixels
    int delayMs; // pause entre deux itérations (en ms)

    void handleEvents(); // touches clavier

public:
    SfmlView(int gridWidth, int gridHeight, int delayMs);

    void render(const Grid &grid) override; // dessine la grille puis attend delai
    bool isOpen() const override;
    void setDelay(int ms);

    // on garde la derneire grille jusqu'a ce que la fenetre se ferme
    void waitUntilClosed(const Grid &grid);
};

#endif
