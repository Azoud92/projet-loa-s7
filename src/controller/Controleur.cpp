#include "Controleur.hpp"
#include "../model/hpp/PieceOperateur.hpp"

Controleur::Controleur(Plateau& plateau, Vue& vue) : plateau(plateau), vue(vue) {}

void Controleur::gererEvenements(sf::RenderWindow& window) {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed || 
            (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)) {
            window.close();
        }
        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            sf::Vector2f worldPos = window.mapPixelToCoords(mousePos);

            std::cout << "Mouse clicked at: " << worldPos.x << ", " << worldPos.y << std::endl;

            for (const auto& piece : plateau.getPieces()) {
                for (const auto& pos : piece->getPositions()) {
                    int TILE_SIZE = vue.getTileSize();
                    sf::FloatRect pieceBounds(pos.getX() * TILE_SIZE + vue.getMarginLeft(), pos.getY() * TILE_SIZE + vue.getMarginTop(), TILE_SIZE, TILE_SIZE);
                    std::cout << "Checking piece at: " << pos.getX() * TILE_SIZE << ", " << pos.getY() * TILE_SIZE << std::endl;
                    if (pieceBounds.contains(worldPos)) {
                        std::cout << "Piece cliquée" << std::endl;
                        auto* PieceOperateur = plateau.getOperateurAtPosition(pos);
                        if (PieceOperateur->getPosition() == pos) {
                            std::cout << "Operateur trouvé" << std::endl;
                            PieceOperateur->trigger(pos, *piece);
                        }
                        vue.mettreAJour();
                        return;
                    }
                }
            }

            
        }
    }
}