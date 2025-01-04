#ifndef LEVEL_VIEW_HPP
#define LEVEL_VIEW_HPP

#include "../../../utils/hpp/Observer.hpp"
#include "../../../utils/hpp/TextConfigurable.hpp"
#include "../../../utils/hpp/Resizable.hpp"
#include <SFML/Graphics.hpp>

/**
 * @class LevelView
 * @brief Vue permettant de sélectionner un niveau dans l'écran d'accueil (pattern MVC / Observer).
 * Implémente l'interface Observer pour être notifié des changements d'état du modèle.
 * Implémente l'interface TextConfigurable pour configurer les textes SFML.
 */
class LevelView final : public Observer, public TextConfigurable, public Resizable {
    public:
        /**
         * @brief Constructeur du LevelView
         * @param width Largeur de la fenêtre
         * @param height Hauteur de la fenêtre
         * @param levelsPerPage Nombre de niveaux par page
         * @throw std::invalid_argument Si le nombre de niveaux par page est inférieur ou égal à 0
         * @throw std::runtime_error Si la police d'écriture ou l'image de fond n'ont pas pu être chargées
         */
        LevelView(float width, float height, int levelsPerPage);

        /**
         * @brief Dessine les éléments de la vue dans la fenêtre SFML
         * @param window Fenêtre SFML dans laquelle dessiner les éléments
         */
        void draw(sf::RenderWindow& window);

        /**
         * @brief Met à jour les éléments de la vue en fonction de l'état du modèle
         */
        void update() override;

        /**
         * @brief Redimensionne les éléments de la vue en fonction de la taille de la fenêtre
         * @param width Nouvelle largeur de la fenêtre
         * @param height Nouvelle hauteur de la fenêtre
         */
        void resize(float width, float height) override;
        
        /**
         * @brief Renvoie l'indice du niveau sélectionné par l'utilisateur en fonction de la position de la souris
         * @param mousePos Position de la souris
         * @return Indice du niveau sélectionné, -1 si aucun niveau n'est sélectionné
         */
        int getSelection(sf::Vector2i mousePos) const;

        /**
         * @brief Vérifie si l'utilisateur a cliqué sur le bouton de page précédente
         * @param mousePos Position de la souris
         * @return true si l'utilisateur a cliqué sur le bouton de page précédente, false sinon
         */
        bool isPreviousPageClicked(sf::Vector2i mousePos) const;

        /**
         * @brief Vérifie si l'utilisateur a cliqué sur le bouton de page suivante
         * @param mousePos Position de la souris
         * @return true si l'utilisateur a cliqué sur le bouton de page suivante, false sinon
         */
        bool isNextPageClicked(sf::Vector2i mousePos) const;

        /**
         * @brief Vérifie si l'utilisateur a cliqué sur le bouton de retour à l'écran d'accueil
         * @param mousePos Position de la souris
         * @return true si l'utilisateur a cliqué sur le bouton de retour, false sinon
         */
        bool isReturnClicked(sf::Vector2i mousePos) const;       

    protected:
        /**
         * @brief Définit les niveaux à afficher dans la vue
         * @param levels Vecteur de niveaux à afficher
         */
        void setLevels(const std::vector<std::string>& levels);

        /**
         * @brief Définit l'état de déblocage des niveaux à afficher dans la vue
         * @param unlockStatus Vecteur d'états de déblocage des niveaux
         */
        void setUnlockStatus(const std::vector<bool>& unlockStatus);

        /**
         * @brief Définit l'état des boutons de navigation de page
         * @param hasNextPage true si la page suivante existe, false sinon
         * @param hasPreviousPage true si la page précédente existe, false sinon
         */
        void setPageNavigation(bool hasNextPage, bool hasPreviousPage);

        /**
         * @brief Définit la page actuelle à afficher
         * @param page Numéro de la page à afficher
         */
        void setCurrentPage(int page);

        friend class LevelController;


    private:
        float width; ///< Largeur de la fenêtre
        float height; ///< Hauteur de la fenêtre
        sf::Font font; ///< Police d'écriture utilisée pour les textes
        std::vector<sf::Text> levelOptions; ///< Niveaux à afficher dans la vue
        sf::Text previousPageButton; ///< Bouton de page précédente
        sf::Text nextPageButton; ///< Bouton de page suivante
        sf::Text returnButton; ///< Bouton de retour à l'écran d'accueil
        sf::Texture backgroundTexture; ///< Texture de l'image de fond
        sf::Sprite backgroundSprite; ///< Image de fond 
        std::vector<std::string> currentLevels; ///< Niveaux actuellement affichés
        std::vector<bool> currentUnlockStatus; ///< État de déblocage des niveaux actuellement affichés
        bool hasPreviousPage; ///< true si la page précédente existe, false sinon
        bool hasNextPage; ///< true si la page suivante existe, false sinon
        int levelsPerPage; ///< Nombre de niveaux par page
        int currentPage; ///< Page actuellement affichée

        /**
         * @brief Configure un texte SFML
         * @param text Texte à configurer
         * @param font Police d'écriture à utiliser
         * @param characterSize Taille des caractères
         * @param color Couleur du texte
         * @param x Position horizontale du texte
         * @param y Position verticale du texte
         */
        void configureText(sf::Text& text, const sf::Font& font, unsigned int characterSize, sf::Color color, float x, float y) const override;

        /**
         * @brief Configure les boutons de la vue et leur affichage
         */
        void configureButtons();
};

#endif // LEVEL_VIEW_HPP