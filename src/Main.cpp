#include <iostream>
#include <SFML/Graphics.hpp>
#include "home/model/hpp/LevelManager.hpp"
#include "home/model/hpp/LevelModel.hpp"
#include "home/view/hpp/LevelView.hpp"
#include "home/controller/hpp/LevelController.hpp"
#include "home/model/hpp/MenuModel.hpp"
#include "home/view/hpp/MenuView.hpp"
#include "home/controller/hpp/MenuController.hpp"
#include "model/hpp/Plateau.hpp"
#include "view/hpp/Vue.hpp"
#include "view/hpp/UI.hpp"
#include "controller/hpp/Controleur.hpp"

#define NB_LEVELS_PER_PAGE 5

enum class State { HOME, LEVEL_SELECTION, IN_GAME };

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 800), "Piece Out");
    window.setPosition(sf::Vector2i(100, 100));

    LevelManager levelManager{"src/levels", "src/data/progression.json"};
    std::vector<std::string> levels = levelManager.getLevels();
    std::vector<bool> progression = levelManager.getProgression();

    LevelModel levelModel{levels, progression, NB_LEVELS_PER_PAGE};
    LevelView levelView{static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y), NB_LEVELS_PER_PAGE};

    State etat = State::HOME;
    int currentLevel = -1;
    LevelController levelController{levelModel, levelView,
    [&etat]() { etat = State::HOME; },
    [&etat, &currentLevel](int level) {
        currentLevel = level;
        etat = State::IN_GAME;
    }};

    MenuModel menuModel;
    MenuView menuView{static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y)};
    MenuController menuController{menuModel, menuView,
    [&etat]() { etat = State::LEVEL_SELECTION; },
    []() { /* TODO : Options */ },
    [&window]() { window.close(); }};

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            else if (event.type == sf::Event::Resized) {
                sf::FloatRect visibleArea(0, 0, event.size.width, event.size.height);
                window.setView(sf::View(visibleArea));

                menuView.resize(event.size.width, event.size.height);
                levelView.resize(event.size.width, event.size.height);
            }
        }

        window.clear();

        if (etat == State::HOME) {
            menuController.handleEvent(event, window);
            menuView.draw(window);
        } else if (etat == State::LEVEL_SELECTION) {
            levelController.handleEvent(event, window);
            levelView.draw(window);
        } else if (etat == State::IN_GAME) {
            if (currentLevel == -1 || currentLevel >= static_cast<int>(levels.size())) {
                etat = State::LEVEL_SELECTION; // Retourne à la sélection si niveau invalide
                continue;
            }

            // Chargement & lancement du niveau
            std::string niveau = levelManager.getLevelByNum(currentLevel);
            Plateau plateau = Plateau::chargerDepuisJson(niveau);
            Vue vue(plateau, window.getSize().x, window.getSize().y);
            UI ui(plateau);
            Controleur controleur(plateau, vue, ui);

            vue.mettreAJour();
            ui.mettreAJour();
            window.clear();
            vue.dessiner(window);
            ui.dessiner(window);
            window.display();

            bool levelCompleted = false;

            while (!levelCompleted && window.isOpen()) {
                controleur.gererEvenements(window);

                if (plateau.isLevelCompleted()) {
                    levelCompleted = true;

                    // On débloque le niveau suivant s'il existe
                    if (currentLevel + 1 < static_cast<int>(progression.size())) {
                        progression[currentLevel + 1] = true;
                        currentLevel++; // Passe au niveau suivant
                        levelModel.setProgression(progression);
                        levelManager.saveProgression(progression);
                        levelController.updateViewData();

                        // On reste dans IN_GAME pour lancer le niveau suivant s'il existe
                    } else {
                        etat = State::LEVEL_SELECTION; // Sinon retourne à la sélection
                        currentLevel = -1;
                    }
                } else if (plateau.maxMouvementsReached()) {
                    etat = State::LEVEL_SELECTION; // On retourne à la sélection en cas d'échec
                    currentLevel = -1;
                    break;
                }
            }
        }

        window.display();
    }
    return 0;
}