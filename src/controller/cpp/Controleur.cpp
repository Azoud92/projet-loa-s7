#include "../hpp/Controleur.hpp"
#include "../../model/hpp/PieceOperateur.hpp"

Controleur::Controleur(Plateau& plateau, Vue& vue, UI& ui) : plateau(plateau), vue(vue), ui(ui) {}

void Controleur::gererEvenements(sf::RenderWindow& window) {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed || 
            (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)) {
            window.close();
        }
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R) {
            plateau.undo();

            vue.mettreAJour();
            ui.mettreAJour();
            window.clear();
            vue.dessiner(window);
            ui.dessiner(window);
            window.display();
            return;
        }
        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            sf::Vector2f worldPos = window.mapPixelToCoords(mousePos);

            for (Piece* piece : plateau.getPieces()) {
                for (const Position& pos : piece->getPositions()) {
                    int TILE_SIZE = vue.getTileSize();
                    sf::FloatRect pieceBounds(pos.getX() * TILE_SIZE + vue.getMarginLeft(), pos.getY() * TILE_SIZE + vue.getMarginTop(), TILE_SIZE, TILE_SIZE);
                    if (pieceBounds.contains(worldPos)) {
                        piece->trigger(pos);
                        plateau.addHistory(piece);
                        piece->addHistory(pos);
                        plateau.incrementNbMouvements();
                        plateau.verify();
                        
                        vue.mettreAJour();
                        ui.mettreAJour();
                        window.clear();
                        vue.dessiner(window);
                        ui.dessiner(window);
                        window.display();

                        return;
                    }
                }
            }
            
        }
    }
}