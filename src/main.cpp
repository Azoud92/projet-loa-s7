#include <SFML/Graphics.hpp>
#include "model/hpp/Plateau.hpp"
#include "view/Vue.hpp"
#include "controller/Controleur.hpp"
#include "model/hpp/PieceConcrete.hpp"
#include "model/hpp/OperateurDeplacement.hpp"

int main() {
    // Exemple pour tester la vue
    std::set<Position> validPositions{ Position(3,1), Position(0, 0), Position(1, 0), Position(2, 0),
                                        Position(0, 1), Position(1, 1), Position(2, 1),
                                        Position(0, 2), Position(1, 2), Position(2, 2) };
    Piece* piece = new PieceConcrete({ Position(0, 0), Position(1, 0), Position(2, 0)});
    PieceOperateur* operateur = new OperateurDeplacement(*piece, Position(0, 0), SUD);
    std::map<Piece*, std::set<Position>> zonesArrivees{ { piece, { Position(0, 2), Position(1, 2), Position(2, 2) } } };
    std::vector<Piece*> pieces{ piece, operateur };
    Plateau plateau(validPositions, zonesArrivees, pieces, 10);
    Vue vue(plateau);
    Controleur controleur(plateau, vue);

    sf::RenderWindow window(sf::VideoMode(800, 600), "Piece Out");

    while (window.isOpen()) {
        controleur.gererEvenements(window);
        vue.mettreAJour();
        vue.dessiner(window);
    }

    return 0;
}