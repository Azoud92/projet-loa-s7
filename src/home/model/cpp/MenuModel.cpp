#include "../hpp/MenuModel.hpp"

#include <stdexcept>

MenuModel::MenuModel() : options{"Jouer", "Options", "Quitter"}, selection{-1} {}

const std::vector<std::string>& MenuModel::getOptions() const {
    return options;
}

int MenuModel::getSelection() const {
    return selection;
}

void MenuModel::setSelection(int selection) {
    if (selection < 0 || selection >= static_cast<int>(options.size())) {
        throw std::invalid_argument("La sélection n'est pas valide et doit être comprise entre 0 et " + std::to_string(options.size() - 1));
    }
    this->selection = selection;
    notifyAll();
}