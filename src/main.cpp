#include <SFML/Graphics.hpp>
#include "model/hpp/Plateau.hpp"
#include "view/hpp/Vue.hpp"
#include "view/hpp/UI.hpp"
#include "view/hpp/Menu.hpp"
#include "controller/hpp/Controleur.hpp"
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
    std::cout << "avant window" << std::endl;
    sf::RenderWindow window(sf::VideoMode(800, 800), "Piece Out");
    window.setPosition(sf::Vector2i(100, 100));
    Menu menu(window.getSize().x, window.getSize().y);
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    int selection = menu.getSelection(sf::Mouse::getPosition(window));
                    if (selection == 0) {
                        // Lancer le jeu
                        goto start_game;
                    } else if (selection == 1) {
                        // Options (à implémenter)
                    } else if (selection == 2) {
                        window.close();
                    }
                }
            }
        }

        window.clear();
        menu.dessiner(window);
        window.display();
    }

start_game:
    /*
    std::set<Position> validPositions = creerPositionsValides(8, 8);
    Piece* piece = new PieceConcrete({ Position(0, 0), Position(1, 0), Position(2, 0), Position(1, 1), Position(1, 2), Position(2, 2), Position(3, 2) });
    OperateurDeplacement* operateur = new OperateurDeplacement(*piece, Position(0, 0), SUD);
    OperateurDeplacement* operateur2 = new OperateurDeplacement(*operateur, Position(2, 0), EST);
    OperateurRotation* operateur3 = new OperateurRotation(*operateur2, Position(1, 0), HORAIRE);
    OperateurSymetrie* operateur4 = new OperateurSymetrie(*operateur3, Position(3, 2), HORIZONTALE);
    OperateurSymetrie* operateur5 = new OperateurSymetrie(*operateur4, Position(1, 2), VERTICALE);
    OperateurRotation* operateur6 = new OperateurRotation(*operateur5, Position(1, 1), ANTI_HORAIRE);

    Piece* piece2 = new PieceConcrete({ Position(5,5), Position(6,5), Position(7,5), Position(6,6) });
    OperateurDeplacement* operateur7 = new OperateurDeplacement(*piece2, Position(5,5), EST);
    OperateurDeplacement* operateur8 = new OperateurDeplacement(*operateur7, Position(7,5), SUD);
    OperateurRotation* operateur9 = new OperateurRotation(*operateur8, Position(6,5), HORAIRE);
    
    Piece* piece1 = new PieceConcrete({ Position(0, 4)});
    OperateurDeplacement* op3 = new OperateurDeplacement(*piece1, Position(0,4), EST);

    std::map<Piece*, std::set<Position>> zonesArrivees{ { operateur6, { Position(5,0), Position(6,0), Position(7,0), Position(5,1), Position(4,2), Position(5,2), Position(6,2) } }, 
                                            { operateur9, { Position(0,6), Position(1,6), Position(2,6), Position(1,7) } },
                                            { op3, { Position(3,4) } } };
    
    std::vector<Piece*> pieces{ operateur6, operateur9, op3 };
    Plateau plateau(validPositions, zonesArrivees, pieces, 25);*/

    Plateau plateau = Plateau::chargerDepuisJson("src/levels/testSimple.json");
    Vue vue(plateau, window.getSize().x, window.getSize().y);
    UI ui(plateau);
    Controleur controleur(plateau, vue, ui);
    vue.mettreAJour();
    ui.mettreAJour();
    window.clear();
    vue.dessiner(window);
    ui.dessiner(window);
    window.display();
    while (window.isOpen()) {
        controleur.gererEvenements(window);

        if (plateau.isLevelCompleted()) {
            window.close();
            std::cout << "Félicitations ! Vous avez terminé le niveau." << std::endl;
        } else if (plateau.maxMouvementsReached()) {
            window.close();
            std::cout << "Vous avez perdu ! Vous avez dépassé le nombre de mouvements autorisés." << std::endl;
        }
    }

    return 0;
}