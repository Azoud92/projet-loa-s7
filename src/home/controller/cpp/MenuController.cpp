#include "../hpp/MenuController.hpp"

MenuController::MenuController(MenuModel& model, MenuView& view, std::function<void()> onPlay, std::function<void()> onOptions, std::function<void()> onQuit)
    : model{model}, view{view}, onPlay{onPlay}, onOptions{onOptions}, onQuit{onQuit} {
        model.addObserver(&view);
        view.setOptions(model.getOptions());
        view.update();
    }

void MenuController::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        int selection = view.getSelection(sf::Mouse::getPosition(window));
        if (selection != -1) {
            model.setSelection(selection);

            switch (selection) {
                case 0:
                    onPlay();
                    break;
                case 1:
                    onOptions();
                    break;
                case 2:
                    onQuit();
                    break;
                default:
                    break;
            }
        }
    }
}