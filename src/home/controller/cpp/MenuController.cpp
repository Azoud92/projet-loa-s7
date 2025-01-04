#include "../hpp/MenuController.hpp"

MenuController::MenuController(MenuModel& model, MenuView& view, std::function<void()> onPlay, std::function<void()> onQuit)
    : model{model}, view{view}, ignoreInitialClick{false}, onPlay{onPlay}, onQuit{onQuit} {
        model.addObserver(&view);
        view.setOptions(model.getOptions());
        view.update();
    }

void MenuController::handleEvent(const sf::Event& event, sf::RenderWindow& window) {

    if (ignoreInitialClick) {
        if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
            ignoreInitialClick = false; // On réinitialise après le clic relaché
        }
        return; // On ignore l'événement si un clic initial a déjà été détecté
    }


    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        int selection = view.getSelection(sf::Mouse::getPosition(window));
        if (selection != -1) {
            model.setSelection(selection);
            ignoreInitialClick = true; // On détecte le clic initial donc on ignore les "faux positifs" qui suivent

            switch (selection) {
                case 0:
                    onPlay();
                    break;
                case 1:
                    onQuit();
                    break;
                default:
                    break;
            }
        }
    }
}