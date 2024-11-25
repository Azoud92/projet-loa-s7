#include "../hpp/UI.hpp"
#include <iostream>

UI::UI(Plateau& plateau) : plateau(plateau) {
    if (!font.loadFromFile("src/fonts/current.otf")) {
        std::cerr << "Erreur lors du chargement de la police" << std::endl;
    }
    
    mouvementsText.setFont(font);
    mouvementsText.setCharacterSize(24);
    mouvementsText.setFillColor(sf::Color::White);
    mouvementsText.setPosition(10, 10);

    niveauText.setFont(font);
    niveauText.setCharacterSize(24);
    niveauText.setFillColor(sf::Color::White);
    niveauText.setPosition(10, 40);
}

void UI::mettreAJour() {
    mouvementsText.setString("Mouvements: " + std::to_string(plateau.getNbMouvements()) + "/" + std::to_string(plateau.getNbMouvementsMax()));
    niveauText.setString("Niveau: TEST"); 
}

void UI::dessiner(sf::RenderWindow& window) {
    window.draw(mouvementsText);
    window.draw(niveauText);
}