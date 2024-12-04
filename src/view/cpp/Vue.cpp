#include "../hpp/Vue.hpp"
#include <iostream>
#include <climits>
#include "../../model/hpp/OperateurDeplacement.hpp"
#include "../../model/hpp/OperateurRotation.hpp"
#include "../../model/hpp/OperateurSymetrie.hpp"

Vue::Vue(Plateau& plateau, float width, float height) : plateau(plateau), width(width), height(height) {
    std::srand(std::time(nullptr));

    if (!backgroundTexture.loadFromFile("src/img/background.jpg")) {
        std::cerr << "Erreur lors du chargement de l'image de fond" << std::endl;
    }
    backgroundSprite.setTexture(backgroundTexture);
    backgroundSprite.setScale(
        width / backgroundTexture.getSize().x,
        height / backgroundTexture.getSize().y
    );

    int minX = INT_MAX, minY = INT_MAX, maxX = INT_MIN, maxY = INT_MIN;
    for (const Position& pos : plateau.getValidPositions()) {
        if (pos.getX() < minX) minX = pos.getX();
        if (pos.getY() < minY) minY = pos.getY();
        if (pos.getX() > maxX) maxX = pos.getX();
        if (pos.getY() > maxY) maxY = pos.getY();
    }

    // on initialise les couleurs des zones d'arrivée de chaque pièce
    for (const auto& pair : plateau.getZonesArrivees()) {
        sf::Color color;
        do {
            color = sf::Color(rand() % 256, rand() % 256, rand() % 256);
        } while ((color.r < 50 && color.g < 50 && color.b < 50) || // proche du noir
                 (color.r > 205 && color.g > 205 && color.b > 205) || // proche du blanc
                 (color.r < 50 && color.g > 205 && color.b > 205)); // proche du cyan
        pieceColors[pair.first] = color;
    }

    // On crée les cases du plateau
    for (const Position& pos : plateau.getValidPositions()) {
        int x = MARGIN_LEFT + (pos.getX() - minX) * TILE_SIZE;
        int y = MARGIN_TOP + (pos.getY() - minY) * TILE_SIZE;

        sf::RectangleShape rectangle(sf::Vector2f(TILE_SIZE, TILE_SIZE));
        rectangle.setPosition(x, y);
        if (plateau.isInArrivalZone(pos)) {
            for (const auto& pair : plateau.getZonesArrivees()) {
                if (pair.second.find(pos) != pair.second.end()) {
                    rectangle.setFillColor(pieceColors[pair.first]);
                    break;
                }
            }
        } else {
            rectangle.setFillColor(sf::Color::Cyan);
        }
        rectangle.setOutlineColor(sf::Color::Black);
        rectangle.setOutlineThickness(1);

        cases.push_back(rectangle);
    }


    if (!texture_rouge.loadFromFile("src/img/texture.jpg")) {
        std::cerr << "Erreur lors du chargement de l'image" << std::endl;
    }

    if (!texture_deplacement.loadFromFile("src/img/fleche_deplacement.png")) {
        std::cerr << "Erreur lors du chargement de l'image de la flèche" << std::endl;
    }

    if (!texture_rotation.loadFromFile("src/img/fleche_rotation.png")) {
        std::cerr << "Erreur lors du chargement de l'image de la flèche" << std::endl;
    }

    if (!texture_symetrie.loadFromFile("src/img/fleche_symetrie.png")) {
        std::cerr << "Erreur lors du chargement de l'image de la flèche" << std::endl;
    }

    // On crée les formes des pièces
    for (const auto& piece : plateau.getPieces()) {
        for (const Position& pos : piece->getPositions()) {
            int x = MARGIN_LEFT + (pos.getX() - minX) * TILE_SIZE;
            int y = MARGIN_TOP + (pos.getY() - minY) * TILE_SIZE;

            sf::RectangleShape pieceShape(sf::Vector2f(TILE_SIZE, TILE_SIZE));
            pieceShape.setPosition(x, y);
            pieceShape.setTexture(&texture_rouge);
            piecesShapes.push_back(pieceShape);

            PieceOperateur* operateur = plateau.getOperateurAtPosition(pos);
            if (operateur != nullptr) {
                if (pos == operateur->getPosition()) {
                    if (auto* operateurDeplacement = dynamic_cast<OperateurDeplacement*>(operateur)) {
                        sf::Sprite deplacementSprite;
                        deplacementSprite.setTexture(texture_deplacement);
                        deplacementSprite.setPosition(x + TILE_SIZE / 2, y + TILE_SIZE / 2);
                        deplacementSprite.setScale(static_cast<float>(TILE_SIZE) / texture_deplacement.getSize().x, static_cast<float>(TILE_SIZE) / texture_deplacement.getSize().y);
                        deplacementSprite.setOrigin(texture_deplacement.getSize().x / 2, texture_deplacement.getSize().y / 2);

                        switch (operateurDeplacement->getSens()) {
                            case EST:
                                deplacementSprite.setRotation(0);
                                break;
                            case SUD:
                                deplacementSprite.setRotation(90);
                                break;
                            case OUEST:
                                deplacementSprite.setRotation(180);
                                break;
                            case NORD:
                                deplacementSprite.setRotation(270);
                                break;
                        }
                        piecesSprites.push_back(deplacementSprite);

                    } else if (auto* operateurRotation = dynamic_cast<OperateurRotation*>(operateur)) {
                        sf::Sprite rotationSprite;
                        rotationSprite.setTexture(texture_rotation);
                        rotationSprite.setPosition(x + TILE_SIZE / 2, y + TILE_SIZE / 2);
                        rotationSprite.setScale(static_cast<float>(TILE_SIZE) / texture_rotation.getSize().x, static_cast<float>(TILE_SIZE) / texture_rotation.getSize().y);
                        rotationSprite.setOrigin(texture_rotation.getSize().x / 2, texture_rotation.getSize().y / 2);

                        switch (operateurRotation->getSens()) {
                            case HORAIRE:
                                rotationSprite.setScale(-rotationSprite.getScale().x, rotationSprite.getScale().y);
                                break;
                            case ANTI_HORAIRE:
                                break;
                        }
                        piecesSprites.push_back(rotationSprite);
                    } else if (auto* operateurSymetrie = dynamic_cast<OperateurSymetrie*>(operateur)) {
                        sf::Sprite symetrieSprite;
                        symetrieSprite.setTexture(texture_symetrie);
                        symetrieSprite.setPosition(x + TILE_SIZE / 2, y + TILE_SIZE / 2);
                        symetrieSprite.setScale(static_cast<float>(TILE_SIZE) / texture_symetrie.getSize().x, static_cast<float>(TILE_SIZE) / texture_symetrie.getSize().y);
                        symetrieSprite.setOrigin(texture_symetrie.getSize().x / 2, texture_symetrie.getSize().y / 2);

                        switch (operateurSymetrie->getSens()) {
                            case HORIZONTALE:
                                symetrieSprite.setRotation(0);
                                break;
                            case VERTICALE:
                                symetrieSprite.setRotation(90);
                                break;
                        }
                        piecesSprites.push_back(symetrieSprite);
                    }

                    
                }
            }
        }
    }
}

void Vue::dessiner(sf::RenderWindow& window) {
    window.clear();
    window.setView(window.getDefaultView());

    window.draw(backgroundSprite);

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

            if (auto* operateur = plateau.getOperateurAtPosition(pos)) {
                if (pos == operateur->getPosition()) {
                    if (auto* operateurDeplacement = dynamic_cast<OperateurDeplacement*>(operateur)) {
                        sf::Sprite deplacementSprite;
                        deplacementSprite.setTexture(texture_deplacement);
                        deplacementSprite.setPosition(x + TILE_SIZE / 2, y + TILE_SIZE / 2);
                        deplacementSprite.setScale(static_cast<float>(TILE_SIZE) / texture_deplacement.getSize().x, static_cast<float>(TILE_SIZE) / texture_deplacement.getSize().y);
                        deplacementSprite.setOrigin(texture_deplacement.getSize().x / 2, texture_deplacement.getSize().y / 2);

                        switch (operateurDeplacement->getSens()) {
                            case EST:
                                deplacementSprite.setRotation(0);
                                break;
                            case SUD:
                                deplacementSprite.setRotation(90);
                                break;
                            case OUEST:
                                deplacementSprite.setRotation(180);
                                break;
                            case NORD:
                                deplacementSprite.setRotation(270);
                                break;
                        }
                        piecesSprites.push_back(deplacementSprite);
                    } else if (auto* operateurRotation = dynamic_cast<OperateurRotation*>(operateur)) {
                        sf::Sprite rotationSprite;
                        rotationSprite.setTexture(texture_rotation);
                        rotationSprite.setPosition(x + TILE_SIZE / 2, y + TILE_SIZE / 2);
                        rotationSprite.setScale(static_cast<float>(TILE_SIZE) / texture_rotation.getSize().x, static_cast<float>(TILE_SIZE) / texture_rotation.getSize().y);
                        rotationSprite.setOrigin(texture_rotation.getSize().x / 2, texture_rotation.getSize().y / 2);

                        switch (operateurRotation->getSens()) {
                            case HORAIRE:
                                rotationSprite.setScale(-rotationSprite.getScale().x, rotationSprite.getScale().y);
                                break;
                            case ANTI_HORAIRE:
                                break;
                        }
                        piecesSprites.push_back(rotationSprite);
                        
                    } else if (auto* operateurSymetrie = dynamic_cast<OperateurSymetrie*>(operateur)) {
                        sf::Sprite symetrieSprite;
                        symetrieSprite.setTexture(texture_symetrie);
                        symetrieSprite.setPosition(x + TILE_SIZE / 2, y + TILE_SIZE / 2);
                        symetrieSprite.setScale(static_cast<float>(TILE_SIZE) / texture_symetrie.getSize().x, static_cast<float>(TILE_SIZE) / texture_symetrie.getSize().y);
                        symetrieSprite.setOrigin(texture_symetrie.getSize().x / 2, texture_symetrie.getSize().y / 2);

                        switch (operateurSymetrie->getSens()) {
                            case HORIZONTALE:
                                symetrieSprite.setRotation(0);
                                break;
                            case VERTICALE:
                                symetrieSprite.setRotation(90);
                                break;
                        }
                        piecesSprites.push_back(symetrieSprite);
                    }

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