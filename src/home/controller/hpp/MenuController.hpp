#ifndef MENU_CONTROLLER_HPP
#define MENU_CONTROLLER_HPP

#include "../../model/hpp/MenuModel.hpp"
#include "../../view/hpp/MenuView.hpp"
#include <functional>
#include <SFML/Graphics.hpp>

/**
 * @class MenuController
 * @brief Contrôleur pour gérer les interactions entre le modèle et la vue du menu principal (pattern MVC).
 */
class MenuController final {
    public:
        /**
         * @brief Constructeur du MenuController.
         * @param model Référence vers le modèle du menu principal.
         * @param view Référence vers la vue du menu principal.
         * @param onPlay Fonction appelée lorsqu'on clique sur le bouton "Jouer".
         * @param onOptions Fonction appelée lorsqu'on clique sur le bouton "Options".
         * @param onQuit Fonction appelée lorsqu'on clique sur le bouton "Quitter".
         */
        MenuController(MenuModel& model, MenuView& view, std::function<void()> onPlay, std::function<void()> onOptions, std::function<void()> onQuit);
        
        /**
         * @brief Gère les événements SFML.
         * @param event Événement SFML à gérer.
         * @param window Fenêtre SFML associée à l'événement.
         */
        void handleEvent(const sf::Event& event, sf::RenderWindow& window);

    private:
        MenuModel& model; ///< Référence vers le modèle
        MenuView& view; ///< Référence vers la vue
        std::function<void()> onPlay; ///< Fonction appelée lorsqu'on clique sur le bouton "Jouer"
        std::function<void()> onOptions; ///< Fonction appelée lorsqu'on clique sur le bouton "Options"
        std::function<void()> onQuit; ///< Fonction appelée lorsqu'on clique sur le bouton "Quitter"
};

#endif // MENU_CONTROLLER_HPP