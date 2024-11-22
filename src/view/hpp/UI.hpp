#ifndef UI_HPP
#define UI_HPP

#include <SFML/Graphics.hpp>
#include "../../model/hpp/Plateau.hpp"

class UI {
public:
    UI(Plateau& plateau);
    void dessiner(sf::RenderWindow& window);
    void mettreAJour();

private:
    Plateau& plateau;
    sf::Font font;
    sf::Text mouvementsText;
    sf::Text niveauText;
};

#endif // UI_HPP