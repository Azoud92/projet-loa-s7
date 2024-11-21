#include <SFML/Graphics.hpp>
#include "model/hpp/Plateau.hpp"
#include "view/Vue.hpp"
#include "controller/Controleur.hpp"
#include "model/hpp/PieceConcrete.hpp"
#include "model/hpp/OperateurDeplacement.hpp"


std::set<Position> creerPositionsValides(int x, int y) {
    std::set<Position> positionsValides;
    for (int i = 0; i < x; i++) {
        for (int j = 0; j < y; j++) {
            positionsValides.insert(Position(i, j));
        }
    }
    return positionsValides;
}

int main() {
    // Exemple pour tester la vue
    std::set<Position> validPositions = creerPositionsValides(8, 8);
    Piece* piece = new PieceConcrete({ Position(0, 0), Position(1, 0), Position(2, 0), Position(1, 1), Position(1, 2), Position(2, 2), Position(3, 2) });
    PieceOperateur* operateur = new OperateurDeplacement(*piece, Position(0, 0), SUD);
    PieceOperateur* operateur2 = new OperateurDeplacement(*operateur, Position(2, 0), EST);
    PieceOperateur* operateur3 = new OperateurRotation(*operateur2, Position(1, 0), HORAIRE);
    PieceOperateur* operateur4 = new OperateurSymetrie(*operateur3, Position(3, 2), HORIZONTALE);
    PieceOperateur* operateur5 = new OperateurSymetrie(*operateur4, Position(1, 2), VERTICALE);
    PieceOperateur* operateur6 = new OperateurRotation(*operateur5, Position(1, 1), ANTI_HORAIRE);

    std::map<Piece*, std::set<Position>> zonesArrivees{ { operateur6, { Position(0, 2), Position(1, 2), Position(2, 2) } } };
    std::vector<Piece*> pieces{ operateur6 };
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