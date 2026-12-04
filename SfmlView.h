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
    bool hasRequest; // vrai si une touche demande un motif qui n'est pas encore pose
    int requestX; // case du curseur au moment de la touche (colonne)
    int requestY; // case du curseur au moment de la touche (ligne)

    int columns; // taille de la grille, pour garder le curseur dedans
    int rows;
    int cursorX; // curseur deplace avec les fleches
    int cursorY;

    int chooseCellSize(int gridWidth, int gridHeight) const; // taille d'une cellule selon la grille
    void createWindow(int gridWidth, int gridHeight);
    void handleEvents(); // fermeture de la fenetre et touches clavier
    void handleKey(sf::Keyboard::Key key); // reaction a une touche
#if SFML_VERSION_MAJOR >= 3
    int patternIndexOf(sf::Keyboard::Scancode scancode) const; // touche physique 1 a 5 -> numero de motif
#endif
    void moveCursor(int dx, int dy); // deplace le curseur sans sortir de la grille
    void requestPattern(int index); // demande le motif numero index au curseur
    void drawGrid(const Grid &grid);
    void drawCursor();
    sf::Color colorOf(const Cell &cell) const;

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
