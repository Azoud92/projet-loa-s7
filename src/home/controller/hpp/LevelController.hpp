#ifndef LEVEL_CONTROLLER_HPP
#define LEVEL_CONTROLLER_HPP

#include "../../model/hpp/LevelModel.hpp"
#include "../../view/hpp/LevelView.hpp"
#include <functional>

/**
 * @class LevelController
 * @brief Contrôleur pour gérer les intéractions entre le modèle et la vue
 * concernant la page d'accueil des niveaux (pattern MVC).
 */
class LevelController final {
    public:
        /**
         * @brief Constructeur du contrôleur
         * @param model Référence vers le modèle
         * @param view Référence vers la vue
         * @param returnToHome Fonction pour retourner à l'écran d'accueil
         */
        LevelController(LevelModel& model, LevelView& view, std::function<void()> onReturnToHome, std::function<void(int)> onLevelSelected);

        /**
         * @brief Gère les événements SFML
         * @param event Événement SFML à gérer
         * @param window Fenêtre SFML pour obtenir la position de la souris
         */
        void handleEvent(sf::Event event, sf::RenderWindow& window);

        /**
         * @brief Met à jour les données de la vue
         */
        void updateViewData();

    private:
        LevelModel& model; ///< Référence vers le modèle
        LevelView& view; ///< Référence vers la vue
        bool ignoreInitialClick; ///< Indique si un clic initial a déjà été détecté (pour éviter que plusieurs clics ne soient détectés sur les boutons "précédent" et "suivant")
        std::function<void()> onReturnToHome; ///< Fonction pour retourner à l'écran d'accueil
        std::function<void(int)> onLevelSelected; ///< Fonction pour sélectionner un niveau

        /**
         * @brief Passe à la page précédente des niveaux (si existante)
         */
        void previousPage();

        /**
         * @brief Passe à la page suivante des niveaux (si existante)
         */
        void nextPage();        
};

#endif // LEVEL_CONTROLLER_HPP