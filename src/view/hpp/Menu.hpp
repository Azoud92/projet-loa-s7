#ifndef MENU_HPP
#define MENU_HPP

#include <SFML/Graphics.hpp>

class Menu {
public:
    Menu(float width, float height);
    void dessiner(sf::RenderWindow& window);
    int getSelection(sf::Vector2i mousePos) const;

private:
    sf::Font font;
    sf::Text menuOptions[3];
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
};

#endif // MENU_HPP