#ifndef GAME_CONTROLLER_HPP
#define GAME_CONTROLLER_HPP

#include "../../model/hpp/Plateau.hpp"
#include "../../view/hpp/GameView.hpp"
#include "../../view/hpp/GameUI.hpp"
#include <unordered_map>

class GameController final {
    public:
        /**
         * @brief Constructeur de GameController
         * @param plateau Référence vers le plateau
         * @param gameView Référence vers la vue du jeu
         * @param gameUI Référence vers la vue informations (numéro niveau, nombre mouvements) du jeu
         */
        GameController(Plateau& plateau, GameView& gameView, GameUI& gameUI);

        /**
         * @brief Gère les événements de la fenêtre
         * @param event Événement à traiter
         * @param window Fenêtre de rendu
         */
        void handleEvent(const sf::Event& event, sf::RenderWindow& window);

        /**
         * @brief Met à jour la vue informations du jeu
         */
        void updateGameUI();

        /**
         * @brief Met à jour la vue du jeu
         */
        void updateGameView();
        

    private:
        Plateau& plateau; ///< Référence vers le plateau (modèle)
        GameView& gameView; ///< Référence vers la vue du jeu
        GameUI& gameUI; ///< Référence vers la vue informations du jeu
        std::unordered_map<Piece*, int> pieceToId; ///< Correspondance pièce -> identifiant
        int nextId = 0; ///< Prochain identifiant à attribuer

        /**
         * @brief Gère le clic sur une pièce
         * @param position Position du clic
         */
        void handlePieceClick(const sf::Vector2f& position);
};

#endif // GAME_CONTROLLER_HPP