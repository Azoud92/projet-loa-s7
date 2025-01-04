#include <iostream>
#include <SFML/Graphics.hpp>
#include "home/model/hpp/LevelManager.hpp"
#include "home/model/hpp/LevelModel.hpp"
#include "home/view/hpp/LevelView.hpp"
#include "home/controller/hpp/LevelController.hpp"
#include "home/model/hpp/MenuModel.hpp"
#include "home/view/hpp/MenuView.hpp"
#include "home/controller/hpp/MenuController.hpp"
#include "game/model/hpp/Plateau.hpp"
#include "game/view/hpp/GameView.hpp"
#include "game/view/hpp/GameUI.hpp"
#include "game/controller/hpp/GameController.hpp"

#define NB_LEVELS_PER_PAGE 5

enum class State { HOME, LEVEL_SELECTION, IN_GAME };

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 800), "Piece Out");
    window.setPosition(sf::Vector2i(100, 100));

    float width = static_cast<float>(window.getSize().x);
    float height = static_cast<float>(window.getSize().y);

    LevelManager levelManager{"src/levels", "src/data/progression.json"};
    std::vector<std::string> levels = levelManager.getLevels();
    std::vector<bool> progression = levelManager.getProgression();

    LevelModel levelModel{levels, progression, NB_LEVELS_PER_PAGE};
    LevelView levelView{width, height, NB_LEVELS_PER_PAGE};

    State etat = State::HOME;
    int currentLevel = -1;

    LevelController levelController{levelModel, levelView,
        [&etat]() { etat = State::HOME; },
        [&etat, &currentLevel](int level) {
            currentLevel = level;
            etat = State::IN_GAME;
        }
    };

    MenuModel menuModel{};
    MenuView menuView{width, height};
    MenuController menuController{menuModel, menuView,
        [&etat]() { etat = State::LEVEL_SELECTION; },
        [&window]() { window.close(); }
    };

    GameController* gameController = nullptr;
    Plateau* plateau = nullptr;
    GameUI* gameUI = nullptr;
    GameView* gameView = nullptr;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            // Gestion des événements généraux
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            else if (event.type == sf::Event::Resized) {
                sf::FloatRect visibleArea(0, 0, event.size.width, event.size.height);
                window.setView(sf::View(visibleArea));

                menuView.resize(event.size.width, event.size.height);
                levelView.resize(event.size.width, event.size.height);

                if (gameUI) gameUI->resize(event.size.width, event.size.height);
                if (gameView) gameView->resize(event.size.width, event.size.height);
                // if (gameView) gameView->update();
            }

            if (etat == State::HOME) {
                menuController.handleEvent(event, window);
            }
            else if (etat == State::LEVEL_SELECTION) {
                levelController.handleEvent(event, window);
            }
            else if (etat == State::IN_GAME && gameController) {
                gameController->handleEvent(event, window);
            }
        }

        window.clear();

        if (etat == State::HOME) {
            menuView.draw(window);
        } 
        else if (etat == State::LEVEL_SELECTION) {
            levelView.draw(window);
        } 
        else if (etat == State::IN_GAME) {
            if (!plateau || !gameView || !gameUI || !gameController) {
                // Initialisation du niveau
                std::string niveau = levels[currentLevel];
                plateau = new Plateau(Plateau::loadFromJSON(niveau, currentLevel + 1));
                gameView = new GameView{width, height};
                gameUI = new GameUI{width, height};
                gameController = new GameController(*plateau, *gameView, *gameUI);

                plateau->addObserver(gameView);
                plateau->addObserver(gameUI);

                gameView->update();
            }

            if (gameView && gameUI) {
                gameView->draw(window);
                gameUI->draw(window);
            }

            // On vérifie si le niveau est terminé
            if (plateau && plateau->isLevelCompleted()) {
                delete gameController;
                delete plateau;
                delete gameUI;
                delete gameView;

                gameController = nullptr;
                plateau = nullptr;
                gameUI = nullptr;
                gameView = nullptr;

                etat = State::LEVEL_SELECTION;

                if (currentLevel + 1 < static_cast<int>(progression.size())) {
                    progression[currentLevel + 1] = true;
                    levelModel.setProgression(progression);
                    levelManager.saveProgression(progression);
                    levelController.updateViewData();
                }
                currentLevel = -1;
            } 
            // Ou si le nombre maximum de mouvements est atteint
            else if (plateau && plateau->isMaxMovesReached()) {
                delete gameController;
                delete plateau;
                delete gameUI;
                delete gameView;

                gameController = nullptr;
                plateau = nullptr;
                gameUI = nullptr;
                gameView = nullptr;

                etat = State::LEVEL_SELECTION;
                currentLevel = -1;
            }
        }

        window.display();
    }

    if (plateau) delete plateau;
    if (gameController) delete gameController;
    if (gameUI) delete gameUI;
    if (gameView) delete gameView;

    return 0;
}