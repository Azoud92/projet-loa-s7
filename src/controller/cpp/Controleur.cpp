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

            for (const auto& piece : plateau.getPieces()) {
                for (const Position& pos : piece->getPositions()) {
                    int TILE_SIZE = vue.getTileSize();
                    sf::FloatRect pieceBounds(pos.getX() * TILE_SIZE + vue.getMarginLeft(), pos.getY() * TILE_SIZE + vue.getMarginTop(), TILE_SIZE, TILE_SIZE);
                    if (pieceBounds.contains(worldPos)) {
                        PieceOperateur* op = plateau.getOperateurAtPosition(pos);
                        if (op == nullptr) {
                            return;
                        }
                        if (op->getPosition() == pos) {
                            if(op->operationIsValid(plateau)){
                                op->trigger(pos, *piece);
                                plateau.addHistory(piece);
                                op->addHistory(pos);
                                plateau.incrementNbMouvements();
                            }
                        }
                        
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