#include "../hpp/MenuView.hpp"

MenuView::MenuView(float width, float height)
    : width{width}, height{height} {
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
}

void MenuView::draw(sf::RenderWindow& window) const {
    window.draw(backgroundSprite);
    for (const sf::Text& option : menuOptions) {
        window.draw(option);
    }
}

int MenuView::getSelection(sf::Vector2i mousePos) const {
    for (int i = 0; i < static_cast<int>(menuOptions.size()); i++) {
        if (menuOptions[i].getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos))) {
            return i;
        }
    }
    return -1;
}

void MenuView::setOptions(const std::vector<std::string>& options) {
    this->options = options;
    update();
}

void MenuView::update() {
    menuOptions.resize(options.size());

    unsigned int characterSize = static_cast<unsigned int>(height * 0.08f);
    float verticalSpacing = height * 0.1f;

    float totalHeight = options.size() * characterSize + (options.size() - 1) * verticalSpacing;

    if (totalHeight > height) {
        characterSize = static_cast<unsigned int>((height / options.size()) * 0.6f);
        verticalSpacing = (height / options.size()) * 0.4f;
        totalHeight = options.size() * characterSize + (options.size() - 1) * verticalSpacing;
    }

    float startY = (height - totalHeight) / 2;

    for (int i = 0; i < static_cast<int>(options.size()); i++) {
        menuOptions[i].setString(options[i]);
        configureText(menuOptions[i], font, characterSize, sf::Color::White, width / 2, startY + i * (characterSize + verticalSpacing));
    }
}

void MenuView::resize(float width, float height) {
    this->width = width;
    this->height = height;

    backgroundSprite.setScale(
        static_cast<float>(width) / backgroundTexture.getSize().x,
        static_cast<float>(height) / backgroundTexture.getSize().y
    );

    update();
}

void MenuView::configureText(sf::Text& text, const sf::Font& font, unsigned int characterSize, sf::Color color, float x, float y) const {
    text.setFont(font);
    text.setCharacterSize(characterSize);
    text.setFillColor(color);
    text.setPosition(x, y);

    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.width / 2, bounds.height / 2);
}