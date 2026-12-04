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

    int selected; // motif choisi avec les touches 1 a 5
    bool hasRequest; // vrai si on a clique et que le motif n'est pas encore pose
    int requestX; // case cliquee (colonne)
    int requestY; // case cliquee (ligne)

    void handleEvents(); // touches clavier et souris

public:
    SfmlView(int gridWidth, int gridHeight, int delayMs);

    void render(const Grid &grid) override; // dessine la grille puis attend delai
    bool isOpen() const override;
    void setDelay(int ms);

    bool isInteractive() const override { return true; }
    bool popPatternRequest(std::string &name, int &x, int &y) override;

    // on garde la derneire grille jusqu'a ce que la fenetre se ferme
    void waitUntilClosed(const Grid &grid);
};

#endif
