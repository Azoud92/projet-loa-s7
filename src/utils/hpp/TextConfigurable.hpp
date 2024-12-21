#ifndef TEXT_CONFIGURABLE_HPP
#define TEXT_CONFIGURABLE_HPP

#include <SFML/Graphics.hpp>

/**
 * @class TextConfigurable
 * @brief Interface fonctionnelle implémentée par les classes qui peuvent configurer un objet sf::Text
 */
class TextConfigurable {
    public:
        /**
         * @brief Configure un objet sf::Text
         * @param text Objet sf::Text à configurer
         * @param font Police de caractères
         * @param characterSize Taille des caractères
         * @param color Couleur du texte
         * @param x Position x du texte
         * @param y Position y du texte
         */
        virtual void configureText(sf::Text& text, const sf::Font& font, unsigned int characterSize, sf::Color color, float x, float y) const = 0;
};

#endif // TEXT_CONFIGURABLE_HPP