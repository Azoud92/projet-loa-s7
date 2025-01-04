#include "../hpp/LevelView.hpp"

#include <iostream>

LevelView::LevelView(float width, float height, int levelsPerPage)
    : width{width}, height{height}, hasPreviousPage{false}, hasNextPage{false}, levelsPerPage{levelsPerPage}, currentPage{0} {
        if (levelsPerPage <= 0) {
            throw std::invalid_argument("Le nombre de niveaux par page doit être supérieur à 0");
        }

        if (!font.loadFromFile("src/res/font/current.otf")) {
            throw std::runtime_error("Impossible de charger la police d'écriture");
        }

        if (!backgroundTexture.loadFromFile("src/res/img/background.jpg")) {
            throw std::runtime_error("Impossible de charger l'image de fond");
        }
        backgroundSprite.setTexture(backgroundTexture);
        backgroundSprite.setScale(
            static_cast<float>(width) / backgroundTexture.getSize().x,
            static_cast<float>(height) / backgroundTexture.getSize().y
        );

        levelOptions.resize(levelsPerPage);

        configureButtons();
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
    unsigned int characterSize = static_cast<unsigned int>(height * 0.06f);
    float verticalSpacing = height * 0.08f;

    float totalHeight = levelsPerPage * characterSize + (levelsPerPage - 1) * verticalSpacing;
    float startY = (height - totalHeight) / 2;

    for (int i = 0; i < levelsPerPage; ++i) {
        if (i < static_cast<int>(currentLevels.size())) {
            levelOptions[i].setString(currentLevels[i]);
            levelOptions[i].setFillColor(currentUnlockStatus[i] ? sf::Color::White : sf::Color(150, 150, 150));
            configureText(levelOptions[i], font, characterSize, levelOptions[i].getFillColor(), width / 2, startY + i * (characterSize + verticalSpacing));
        } else {
            levelOptions[i].setString("");
        }
    }

    configureButtons();
}

void LevelView::resize(float width, float height) {
    this->width = width;
    this->height = height;

    backgroundSprite.setScale(
        static_cast<float>(width) / backgroundTexture.getSize().x,
        static_cast<float>(height) / backgroundTexture.getSize().y
    );

    update();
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

void LevelView::configureText(sf::Text& text, const sf::Font& font, unsigned int characterSize, sf::Color color, float x, float y) const {
    text.setFont(font);
    text.setCharacterSize(characterSize);
    text.setFillColor(color);
    text.setPosition(x, y);

    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.width / 2, bounds.height / 2);
}

void LevelView::configureButtons() {
    unsigned int buttonFontSize = static_cast<unsigned int>(height * 0.04f);
    float marginX = width * 0.05f;
    float marginY = height * 0.05f;

    // Bouton Précédent
    configureText(previousPageButton, font, buttonFontSize, sf::Color::White, marginX, height - marginY);
    previousPageButton.setString("Precedent");
    sf::FloatRect prevBounds = previousPageButton.getLocalBounds();
    previousPageButton.setPosition(marginX + prevBounds.width / 2, height - marginY - prevBounds.height / 2);

    // Bouton Suivant
    configureText(nextPageButton, font, buttonFontSize, sf::Color::White, width - marginX, height - marginY);
    nextPageButton.setString("Suivant");
    sf::FloatRect nextBounds = nextPageButton.getLocalBounds();
    nextPageButton.setPosition(width - marginX - nextBounds.width / 2, height - marginY - nextBounds.height / 2);

    // Bouton Retour
    float returnMarginX = width * 0.02f;
    float returnMarginY = height * 0.02f;
    configureText(returnButton, font, buttonFontSize, sf::Color::White, returnMarginX, returnMarginY);
    returnButton.setString("Retour");
    sf::FloatRect returnBounds = returnButton.getLocalBounds();
    returnButton.setPosition(returnMarginX + returnBounds.width / 2, returnMarginY + returnBounds.height / 2);
}
