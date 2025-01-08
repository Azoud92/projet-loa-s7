#include "../hpp/GameUI.hpp"

GameUI::GameUI(float width, float height)
    : width{width}, height{height},
    currentLevelText{"Niveau 0"}, currentMovesText{"Mouvements : 0/0"}, currentMessageText{""} {
        if (!font.loadFromFile("src/res/font/current.otf")) {
            throw std::runtime_error("Erreur lors du chargement de la police de caractères.");
        }
        resize(width, height);
    }

void GameUI::setLevelText(const std::string& text) {
    currentLevelText = text;
}

void GameUI::setMovesText(const std::string& text) {
    currentMovesText = text;
}

void GameUI::draw(sf::RenderWindow& window) const {
    window.draw(levelText);
    window.draw(movesText);
    if (isMaxMovesReached) {
        window.draw(messageText);
    }
}

void GameUI::update() {
    levelText.setString(currentLevelText);
    movesText.setString(currentMovesText);
    messageText.setString(currentMessageText);
}

void GameUI::resize(float width, float height) {
    this->width = width;
    this->height = height;

    float characterSize = width * 0.03f;
    float marginX = width * 0.02f;
    float marginY = height * 0.02f;

    configureText(levelText, font, static_cast<unsigned int>(characterSize), sf::Color::White, marginX, marginY);
    configureText(movesText, font, static_cast<unsigned int>(characterSize), sf::Color::White, marginX, marginY + characterSize * 1.5f);
    configureText(messageText, font, static_cast<unsigned int>(characterSize), sf::Color::Red, marginX, height - characterSize - marginY);
    }

void GameUI::configureText(sf::Text& text, const sf::Font& font, unsigned int characterSize, sf::Color color, float x, float y) const {
    text.setFont(font);
    text.setCharacterSize(characterSize);
    text.setFillColor(color);
    text.setPosition(x, y);
}

void GameUI::maxMovesReached() {
    isMaxMovesReached = true;
    currentMessageText = "Maximum moves reached!";
}

void GameUI::maxMovesNotReached() {
    isMaxMovesReached = false;
    currentMessageText = "";
}