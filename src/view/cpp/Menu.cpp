#include "../hpp/Menu.hpp"
#include <iostream>

Menu::Menu(float width, float height) {
    if (!font.loadFromFile("src/fonts/current.otf")) {
        std::cerr << "Erreur lors du chargement de la police" << std::endl;
    }

    if (!backgroundTexture.loadFromFile("src/img/background.jpg")) {
        std::cerr << "Erreur lors du chargement de l'image de fond" << std::endl;
    }
    backgroundSprite.setTexture(backgroundTexture);
    backgroundSprite.setScale(
        width / backgroundTexture.getSize().x,
        height / backgroundTexture.getSize().y
    );

    std::string options[] = {"Jouer", "Options", "Quitter"};
    for (int i = 0; i < 3; ++i) {
        menuOptions[i].setFont(font);
        menuOptions[i].setFillColor(sf::Color::White);
        menuOptions[i].setString(options[i]);
        menuOptions[i].setPosition(sf::Vector2f(width / 2, height / (3 + 1) * (i + 1)));
        menuOptions[i].setCharacterSize(50);
        menuOptions[i].setOrigin(menuOptions[i].getLocalBounds().width / 2, menuOptions[i].getLocalBounds().height / 2);
    }
}

void Menu::dessiner(sf::RenderWindow& window) {
    window.draw(backgroundSprite);
    for (int i = 0; i < 3; ++i) {
        window.draw(menuOptions[i]);
    }
}

int Menu::getSelection(sf::Vector2i mousePos) const {
    for (int i = 0; i < 3; ++i) {
        if (menuOptions[i].getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos))) {
            return i;
        }
    }
    return -1;
}