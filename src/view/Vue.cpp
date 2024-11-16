#include "Vue.hpp"
#include <iostream>
#include <climits>
#include "../model/hpp/OperateurDeplacement.hpp"

Vue::Vue(Plateau& plateau) : plateau(plateau), trame(sf::Lines) {
    int minX = INT_MAX, minY = INT_MAX, maxX = INT_MIN, maxY = INT_MIN;
    for (const auto& pos : plateau.getValidPositions()) {
        if (pos.getX() < minX) minX = pos.getX();
        if (pos.getY() < minY) minY = pos.getY();
        if (pos.getX() > maxX) maxX = pos.getX();
        if (pos.getY() > maxY) maxY = pos.getY();
    }

    // On crée les cases du plateau
    for (const auto& pos : plateau.getValidPositions()) {
        int x = MARGIN_LEFT + (pos.getX() - minX) * TILE_SIZE;
        int y = MARGIN_TOP + (pos.getY() - minY) * TILE_SIZE;

        sf::RectangleShape rectangle(sf::Vector2f(TILE_SIZE, TILE_SIZE));
        rectangle.setPosition(x, y);
        rectangle.setFillColor(sf::Color::Cyan);
        rectangle.setOutlineColor(sf::Color::Blue);
        rectangle.setOutlineThickness(1);

        cases.push_back(rectangle);
    }

    if (!texture_rouge.loadFromFile("src/img/texture.jpg")) {
        std::cerr << "Erreur lors du chargement de l'image" << std::endl;
    }

    if (!texture_fleche.loadFromFile("src/img/fleche.png")) {
        std::cerr << "Erreur lors du chargement de l'image de la flèche" << std::endl;
    }

    // On crée les formes des pièces
    for (const auto& piece : plateau.getPieces()) {
        for (const auto& pos : piece->getPositions()) {
            int x = MARGIN_LEFT + (pos.getX() - minX) * TILE_SIZE;
            int y = MARGIN_TOP + (pos.getY() - minY) * TILE_SIZE;

            sf::RectangleShape pieceShape(sf::Vector2f(TILE_SIZE, TILE_SIZE));
            pieceShape.setPosition(x, y);
            pieceShape.setTexture(&texture_rouge);
            piecesShapes.push_back(pieceShape);

             if (auto* operateurDeplacement = dynamic_cast<OperateurDeplacement*>(piece)) {
                if (pos == operateurDeplacement->getPosition()) {
                    sf::Sprite arrowSprite;
                    arrowSprite.setTexture(texture_fleche);
                    arrowSprite.setPosition(x + TILE_SIZE / 2, y + TILE_SIZE / 2);
                    arrowSprite.setScale(static_cast<float>(TILE_SIZE) / texture_fleche.getSize().x, static_cast<float>(TILE_SIZE) / texture_fleche.getSize().y);
                    arrowSprite.setOrigin(texture_fleche.getSize().x / 2, texture_fleche.getSize().y / 2);

                    switch (operateurDeplacement->getSens()) {
                        case EST:
                            arrowSprite.setRotation(0);
                            std::cout << "Rotation 0" << std::endl;
                            break;
                        case SUD:
                            arrowSprite.setRotation(90);
                            std::cout << "Rotation 90" << std::endl;
                            break;
                        case OUEST:
                            arrowSprite.setRotation(180);
                            std::cout << "Rotation 180" << std::endl;
                            break;
                        case NORD:
                            arrowSprite.setRotation(270);
                            std::cout << "Rotation 270" << std::endl;
                            break;
                    }
                piecesSprites.push_back(arrowSprite);
                }
            }
        }
    }

}

void Vue::dessiner(sf::RenderWindow& window) {
    window.clear();
    window.setView(window.getDefaultView());

    for (const auto& rectangle : cases) {
        window.draw(rectangle);
    }

    for (const auto& pieceShape : piecesShapes) {
        window.draw(pieceShape);
    }

    for (const auto& pieceSprite : piecesSprites) {
        window.draw(pieceSprite);
    }

    window.display();
}

void Vue::mettreAJour() {
    piecesShapes.clear();
    piecesSprites.clear();

    int minX = INT_MAX, minY = INT_MAX, maxX = INT_MIN, maxY = INT_MIN;
    for (const auto& pos : plateau.getValidPositions()) {
        if (pos.getX() < minX) minX = pos.getX();
        if (pos.getY() < minY) minY = pos.getY();
        if (pos.getX() > maxX) maxX = pos.getX();
        if (pos.getY() > maxY) maxY = pos.getY();
    }

    for (const auto& piece : plateau.getPieces()) {
        for (const auto& pos : piece->getPositions()) {
            int x = MARGIN_LEFT + (pos.getX() - minX) * TILE_SIZE;
            int y = MARGIN_TOP + (pos.getY() - minY) * TILE_SIZE;

            sf::RectangleShape pieceShape(sf::Vector2f(TILE_SIZE, TILE_SIZE));
            pieceShape.setPosition(x, y);
            pieceShape.setTexture(&texture_rouge);
            piecesShapes.push_back(pieceShape);

            if (auto* operateurDeplacement = dynamic_cast<OperateurDeplacement*>(piece)) {
                if (pos == operateurDeplacement->getPosition()) {
                    sf::Sprite arrowSprite;
                    arrowSprite.setTexture(texture_fleche);
                    arrowSprite.setPosition(x + TILE_SIZE / 2, y + TILE_SIZE / 2);
                    arrowSprite.setScale(static_cast<float>(TILE_SIZE) / texture_fleche.getSize().x, static_cast<float>(TILE_SIZE) / texture_fleche.getSize().y);
                    arrowSprite.setOrigin(texture_fleche.getSize().x / 2, texture_fleche.getSize().y / 2);

                    switch (operateurDeplacement->getSens()) {
                        case EST:
                            arrowSprite.setRotation(0);
                            break;
                        case SUD:
                            arrowSprite.setRotation(90);
                            break;
                        case OUEST:
                            arrowSprite.setRotation(180);
                            break;
                        case NORD:
                            arrowSprite.setRotation(270);
                            break;
                    }
                    piecesSprites.push_back(arrowSprite);
                }
            }
        }
    }
}

int Vue::getTileSize() const {
    return TILE_SIZE;
}

int Vue::getMarginLeft() const {
    return MARGIN_LEFT;
}

int Vue::getMarginTop() const {
    return MARGIN_TOP;
}