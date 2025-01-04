#ifndef MENU_VIEW_HPP
#define MENU_VIEW_HPP

#include "../../../utils/hpp/Observer.hpp"
#include "../../../utils/hpp/TextConfigurable.hpp"
#include "../../../utils/hpp/Resizable.hpp"
#include <SFML/Graphics.hpp>

/**
 * @class MenuView
 * @brief Vue pour afficher le menu principal du jeu (pattern MVC).
 * Implémente les interfaces Observer, TextConfigurable et Resizable.
 */
class MenuView final : public Observer, public TextConfigurable, public Resizable {
    public:
        /**
         * @brief Constructeur de MenuView.
         * @param width Largeur de la fenêtre.
         * @param height Hauteur de la fenêtre.
         */
        MenuView(float width, float height);

        /**
         * @brief Dessine les éléments du menu principal.
         * @param window Fenêtre SFML où dessiner les éléments.
         */
        void draw(sf::RenderWindow& window) const;

        /**
         * @brief Renvoie l'index de l'option sélectionnée.
         * @param mousePos Position de la souris.
         * @return Index de l'option sélectionnée.
         */
        int getSelection(sf::Vector2i mousePos) const;

        /**
         * @brief Met à jour les éléments du menu principal.
         */
        void update() override;

        /**
         * @brief Redimensionne les éléments du menu principal.
         * @param width Nouvelle largeur de la fenêtre.
         * @param height Nouvelle hauteur de la fenêtre.
         */
        void resize(float width, float height) override;

    protected:
        /**
         * @brief Définit les options du menu.
         * @param options Vecteur d'options à définir.
         */
        void setOptions(const std::vector<std::string>& options);
        friend class MenuController;

    private:
        float width; ///< Largeur de la fenêtre.
        float height; ///< Hauteur de la fenêtre.
        sf::Font font; ///< Police d'écriture.
        std::vector<sf::Text> menuOptions; ///< Options du menu à afficher.
        std::vector<std::string> options; ///< Texte des options du menu.
        sf::Texture backgroundTexture; ///< Texture de l'image de fond.
        sf::Sprite backgroundSprite; ///< Image de fond.

        /**
         * @brief Configure un texte SFML.
         * @param text Texte SFML à configurer.
         * @param font Police d'écriture à utiliser.
         * @param characterSize Taille des caractères.
         * @param color Couleur du texte.
         * @param x Position horizontale du texte.
         * @param y Position verticale du texte.
         */
        void configureText(sf::Text& text, const sf::Font& font, unsigned int characterSize, sf::Color color, float x, float y) const override;
};

#endif // MENU_VIEW_HPP