#ifndef GAME_UI_HPP
#define GAME_UI_HPP

#include "../../../utils/hpp/Observer.hpp"
#include "../../../utils/hpp/Resizable.hpp"
#include "../../../utils/hpp/TextConfigurable.hpp"

/**
 * @class GameUI
 * @brief Classe représentant la vue pour afficher les informations du jeu (niveau,
 * nombre de mouvements).
 * Implémente Observer pour être notifié des changements de modèle,
 * Resizable pour s'adapter à la taille de la fenêtre,
 * et TextConfigurable pour centraliser la gestion des textes.
 */
class GameUI final : public Observer, public Resizable, public TextConfigurable {
    public:
        /**
         * @brief Constructeur de GameUI
         * @param font Police de caractères
         * @param width Largeur de la fenêtre
         * @param height Hauteur de la fenêtre
         */
        GameUI(float width, float height);

        /**
         * @brief Dessine les informations du jeu
         * @param window Fenêtre de rendu
         */
        void draw(sf::RenderWindow& window) const;
        
        /**
         * @brief Met à jour les informations du jeu (appelé lors de changements de modèle)
         */
        void update() override;

        /**
         * @brief Redimensionne les éléments de la vue
         * @param width Nouvelle largeur
         * @param height Nouvelle hauteur
         */
        void resize(float width, float height) override;

        /**
         * @brief Met à jour la vue pour indiquer que le nombre maximum de mouvements a été atteint
         */
        void maxMovesReached();

        /**
         * @brief Met à jour la vue pour indiquer que le nombre maximum de mouvements n'est pas atteint
         */
        void maxMovesNotReached();

    protected:
        /**
         * @brief Modifie le texte du niveau
         * @param text Nouveau texte du niveau
         */       
        void setLevelText(const std::string& text);

        /**
         * @brief Modifie le texte du nombre de mouvements
         * @param text Nouveau texte du nombre de mouvements
         */
        void setMovesText(const std::string& text);

        friend class GameController;

    private:
        float width; ///< Largeur de la fenêtre
        float height; ///< Hauteur de la fenêtre
        sf::Font font; ///< Police de caractères
        sf::Text levelText; ///< Texte du niveau
        sf::Text movesText; ///< Texte du nombre de mouvements   
        sf::Text messageText; ///< Texte pour afficher un message
        std::string currentLevelText; ///< Texte actuel du niveau
        std::string currentMovesText; ///< Texte actuel du nombre de mouvements
        std::string currentMessageText; ///< Texte actuel du message
        bool isMaxMovesReached = false; ///< Indique si le nombre maximum de mouvements a été atteint

        /**
         * @brief Configure un objet sf::Text
         * @param text Objet sf::Text à configurer
         * @param font Police de caractères
         * @param characterSize Taille des caractères
         * @param color Couleur du texte
         * @param x Position x du texte
         * @param y Position y du texte
         */
        void configureText(sf::Text& text, const sf::Font& font, unsigned int characterSize, sf::Color color, float x, float y) const override;
};

#endif // GAME_UI_HPP