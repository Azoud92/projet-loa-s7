#ifndef CONTROLEUR_HPP
#define CONTROLEUR_HPP

#include "../../model/hpp/Plateau.hpp"
#include "../../view/hpp/Vue.hpp"
#include "../../view/hpp/UI.hpp"

class Controleur {
public:
    Controleur(Plateau& plateau, Vue& vue, UI& ui);
    void gererEvenements(sf::RenderWindow& window);

private:
    Plateau& plateau;
    Vue& vue;
    UI& ui;
};

#endif // CONTROLEUR_HPP