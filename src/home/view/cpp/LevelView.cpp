#include "../hpp/LevelView.hpp"

#include <iostream>

LevelView::LevelView(unsigned int width, unsigned int height, int levelsPerPage)
    : hasPreviousPage{false}, hasNextPage{false}, levelsPerPage{levelsPerPage}, currentPage{0} {
        if (levelsPerPage <= 0) {
            throw std::invalid_argument("Le nombre de niveaux par page doit être supérieur à 0");
        }

        if (!font.loadFromFile("src/fonts/current.otf")) {
            throw std::runtime_error("Impossible de charger la police d'écriture");
        }

        if (!backgroundTexture.loadFromFile("src/img/background.jpg")) {
            throw std::runtime_error("Impossible de charger l'image de fond");
        }
        backgroundSprite.setTexture(backgroundTexture);
        backgroundSprite.setScale(
            static_cast<float>(width) / backgroundTexture.getSize().x,
            static_cast<float>(height) / backgroundTexture.getSize().y
        );

        levelOptions.resize(levelsPerPage);
        float levelFontSize = height * 0.05;
        for (int i = 0; i < levelsPerPage; ++i) {
            configureText(levelOptions[i], font, static_cast<unsigned int>(levelFontSize), sf::Color::White, width * 0.5, (height * 0.1) + i * (height * 0.1));
        }

        float buttonFontSize = height * 0.03;
        float marginX = width * 0.05;
        float marginY = height * 0.05;

        configureText(previousPageButton, font, static_cast<unsigned int>(buttonFontSize), sf::Color::White, marginX, height - marginY);
        configureText(nextPageButton, font, static_cast<unsigned int>(buttonFontSize), sf::Color::White, width - marginX, height - marginY);

        previousPageButton.setString("Precedent");
        nextPageButton.setString("Suivant");
        sf::FloatRect nextPageBounds = nextPageButton.getLocalBounds();
        nextPageButton.setPosition(width - marginX - nextPageBounds.width, height - marginY);
    
        float returnMarginX = width * 0.02;
        float returnMarginY = height * 0.02;
        configureText(returnButton, font, static_cast<unsigned int>(buttonFontSize), sf::Color::White, returnMarginX, returnMarginY);
        returnButton.setString("Retour");
    }


void LevelView::draw(sf::RenderWindow& window) {
    window.draw(backgroundSprite);

    for (int i = 0; i < levelsPerPage; i++) {
        if (i < static_cast<int>(currentLevels.size())) {
            window.draw(levelOptions[i]);
        }
    }

    if (hasPreviousPage) {
        window.draw(previousPageButton);
    }

    if (hasNextPage) {
        window.draw(nextPageButton);
    }

    window.draw(returnButton);
}

void LevelView::update() {
    for (int i = 0; i < levelsPerPage; ++i) {
        if (i < static_cast<int>(currentLevels.size())) {
            levelOptions[i].setString(currentLevels[i]);
            levelOptions[i].setFillColor(currentUnlockStatus[i] ? sf::Color::White : sf::Color(150, 150, 150));
            sf::FloatRect bounds = levelOptions[i].getLocalBounds();
            levelOptions[i].setOrigin(bounds.width / 2, bounds.height / 2);
        } else {
            levelOptions[i].setString("");
        }
    }
}

int LevelView::getSelection(sf::Vector2i mousePos) const {
    for (int i = 0; i < levelsPerPage; i++) {
        if (levelOptions[i].getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos))) {
            return i + currentPage * levelsPerPage;
        }
    }
    return -1;
}

bool LevelView::isPreviousPageClicked(sf::Vector2i mousePos) const {
    return previousPageButton.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos));
}

bool LevelView::isNextPageClicked(sf::Vector2i mousePos) const {
    return nextPageButton.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos));
}

bool LevelView::isReturnClicked(sf::Vector2i mousePos) const {
    return returnButton.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos));
}

void LevelView::setLevels(const std::vector<std::string>& levels) {
    currentLevels = levels;
}

void LevelView::setUnlockStatus(const std::vector<bool>& unlockStatus) {
    currentUnlockStatus = unlockStatus;
}

void LevelView::setPageNavigation(bool hasNext, bool hasPrevious) {
    hasNextPage = hasNext;
    hasPreviousPage = hasPrevious;
}

void LevelView::setCurrentPage(int page) {
    currentPage = page;
}

void LevelView::configureText(sf::Text& text, const sf::Font& font, unsigned int charSize, const sf::Color& color, float x, float y) {
    text.setFont(font);
    text.setCharacterSize(charSize);
    text.setFillColor(color);
    text.setPosition(x, y);
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.width / 2, bounds.height / 2);
}