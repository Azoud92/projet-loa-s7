#include "../hpp/LevelController.hpp"

LevelController::LevelController(LevelModel& model, LevelView& view, std::function<void()> onReturnToHome, std::function<void(int)> onLevelSelected)
    : model{model}, view{view}, ignoreInitialClick{false}, onReturnToHome{onReturnToHome}, onLevelSelected{onLevelSelected} {
        model.addObserver(&view);
        updateViewData();
    }

void LevelController::handleEvent(sf::Event event, sf::RenderWindow& window) {
    /* Nécessaire car lorsque l'on clique sur le bouton de navigation,
    *  le clic est détecté plusieurs fois comme les boutons "précédents" et "suivants"
    *  sont présents à la même position à travers les pages.
    * 
    *  Si on ne gérait pas cela, si p. ex. on cliquait sur "suivant", on se retrouverait
    *  à la dernière page.
    */
    if (ignoreInitialClick) {
        if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
            ignoreInitialClick = false; // On réinitialise après le clic relaché
        }
        return; // On ignore l'événement si un clic initial a déjà été détecté
    }

    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            if (view.isNextPageClicked(mousePos)) {
                nextPage();
                ignoreInitialClick = true; // On détecte le clic initial donc on ignore les "faux positifs" qui suivent
            } else if (view.isPreviousPageClicked(mousePos)) {
                previousPage();
                ignoreInitialClick = true;
            }
            else if (view.isReturnClicked(mousePos)) {
                onReturnToHome();
            }
            else {
                int selection = view.getSelection(mousePos);
                if (selection != -1 && model.getProgressionForPage()[selection % model.getNbLevelsPerPage()]) {
                    onLevelSelected(selection);
                }
            }
        }
    }
}

void LevelController::previousPage() {
    if (model.getCurrentPage() > 0) {
        model.previousPage();
        view.setLevels(model.getReadableLevelsForPage());
        view.setUnlockStatus(model.getProgressionForPage());
        view.setPageNavigation(
            model.getCurrentPage() + 1 < model.getTotalPages(),
            model.getCurrentPage() > 0
        );
        view.setCurrentPage(model.getCurrentPage());
        view.update();
    }
}

void LevelController::nextPage() {
    if (model.getCurrentPage() + 1 < model.getTotalPages()) {
        model.nextPage();
        updateViewData();
    }
}

void LevelController::updateViewData() {
    view.setLevels(model.getReadableLevelsForPage());
    view.setUnlockStatus(model.getProgressionForPage());
    view.setPageNavigation(
        model.getCurrentPage() + 1 < model.getTotalPages(),
        model.getCurrentPage() > 0
    );
    view.setCurrentPage(model.getCurrentPage());
    view.update();
}