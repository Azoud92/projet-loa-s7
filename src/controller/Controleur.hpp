#ifndef CONTROLEUR_HPP
#define CONTROLEUR_HPP

#include "../model/hpp/Plateau.hpp"
#include "../view/Vue.hpp"

class Controleur {
public:
    Controleur(Plateau& plateau, Vue& vue);
    void gererEvenements(sf::RenderWindow& window);

private:
    Plateau& plateau;
    Vue& vue;
};

#endif // CONTROLEUR_HPP