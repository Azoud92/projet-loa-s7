#ifndef RESIZABLE_HPP
#define RESIZABLE_HPP

/**
 * @class Resizable
 * @brief Interface fonctionnelle pour les objets redimensionnables (fenêtres, etc.)
 */
class Resizable {
    public:
        /**
         * @brief Redimensionne l'objet
         * @param width Nouvelle largeur
         * @param height Nouvelle hauteur
         */
        virtual void resize(float width, float height) = 0;
};

#endif // RESIZABLE_HPP