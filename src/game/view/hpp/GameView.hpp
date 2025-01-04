#ifndef GAME_VIEW_HPP
#define GAME_VIEW_HPP

#include "../../../utils/hpp/Observer.hpp"
#include "../../../utils/hpp/Resizable.hpp"
#include <set>
#include "../../model/hpp/Position.hpp"
#include <SFML/Graphics.hpp>

#define BACKGROUND_COLOR sf::Color(30, 30, 60) ///< Bleu nuit
#define DEFAULT_COLOR sf::Color(255, 0, 255) ///< Magenta par défaut

/**
 * @struct ColorComparator
 * @brief Comparateur de couleurs pour les std::map. 
 */
struct ColorComparator {
    bool operator()(const sf::Color& lhs, const sf::Color& rhs) const {
        return std::tie(lhs.r, lhs.g, lhs.b, lhs.a) < std::tie(rhs.r, rhs.g, rhs.b, rhs.a);
    }
};

/**
 * @struct DrawablePiece
 * @brief Représente une pièce dessinable.
 */
struct DrawablePiece {
    int id; ///< Identifiant unique de la pièce
    std::vector<Position> positions; ///< Positions de la pièce
    sf::Color color; ///< Couleur de la pièce
};

/**
 * @struct DrawableOperator
 * @brief Représente un opérateur de pièce dessinable.
 */
struct DrawableOperator {
    Position position; ///< Position de l'opérateur
    std::string type; ///< Type de l'opérateur
    int direction; ///< Direction de l'opérateur
};

/**
 * @struct OffsetData
 * @brief Contient les données de décalage pour centrer les pièces et les opérateurs.
 */
struct OffsetData {
    int minX; ///< Limite minimale en x
    int minY; ///< Limite minimale en y
    int maxX; ///< Limite maximale en x
    int maxY; ///< Limite maximale en y
    int gridWidth; ///< Largeur de la grille
    int gridHeight; ///< Hauteur de la grille
    float offsetX; ///< Offset en x
    float offsetY; ///< Offset en y
};

/**
 * @class GameView
 * @brief Vue du jeu (plateau, pièces, opérateurs, etc.)
 * 
 * Implémente l'interface Observer pour être notifié des changements de l'objet observé (Plateau).
 * 
 * Implémente l'interface Resizable pour être redimensionnable.
 */
class GameView final : public Observer, public Resizable {
    public:
        /**
         * @brief Constructeur de GameView
         * @param width Largeur de la vue
         * @param height Hauteur de la vue
         */
        GameView(float width, float height);

        /**
         * @brief Renvoie la taille des cellules
         * @return Taille des cellules
         */
        float getCellSize() const;

        /**
         * @brief Renvoie la couleur de la zone d'arrivée associée à une pièce (magenta par défaut)
         * @param pieceId Identifiant de la pièce
         * @return Couleur de la zone d'arrivée
         */
        sf::Color getArrivalZoneColor(int pieceId) const;

        /**
         * @brief Dessine la vue
         * @param window Fenêtre de rendu
         */
        void draw(sf::RenderWindow& window) const;

        /**
         * @brief Met à jour la vue
         */
        void update() override;

        /**
         * @brief Redimensionne la vue
         * @param width Nouvelle largeur
         * @param height Nouvelle hauteur
         */
        void resize(float width, float height) override;

        /**
         * @brief Calcule les limites et les offsets pour centrer les pièces et les opérateurs
         * @return Données de décalage
         */
        OffsetData calculateOffsets() const;

    protected:
        /**
         * @brief Définit les cellules valides
         * @param validCells Cellules valides
         */
        void setValidCells(const std::set<Position>& validCells);

        /**
         * @brief Définit les pièces dessinables
         * @param drawablePieces Pièces dessinables
         */
        void setDrawablePieces(const std::vector<DrawablePiece>& drawablePieces);

        /**
         * @brief Définit les opérateurs dessinables
         * @param drawableOperators Opérateurs dessinables
         */
        void setDrawableOperators(const std::vector<DrawableOperator>& drawableOperators);

        /**
         * @brief Définit les zones d'arrivée
         * @param arrivalZones Zones d'arrivée (id. pièce associée, positions)
         */
        void setArrivalZones(const std::map<int, std::set<Position>>& arrivalZones);

        friend class GameController;
        
    private:
        float width; ///< Largeur de la vue
        float height; ///< Hauteur de la vue
        float cellSize; ///< Taille des cellules
        std::set<Position> validCells; ///< Cellules valides
        std::map<int, std::set<Position>> arrivalZones; ///< Zones d'arrivée
        std::map<int, sf::Color> arrivalZoneColors; ///< Couleurs des zones d'arrivée
        std::vector<sf::RectangleShape> cells; ///< Cellules à dessiner
        std::vector<sf::RectangleShape> piecesShapes; ///< Formes des pièces à dessiner
        std::vector<sf::Sprite> operatorsSprites; ///< Sprites des opérateurs à dessiner
        std::vector<DrawablePiece> drawablePieces; ///< Pièces dessinables
        std::vector<DrawableOperator> drawableOperators; ///< Opérateurs dessinables
        
        sf::Texture textureRotation; ///< Texture de rotation
        sf::Texture textureSymmetry; ///< Texture de symétrie
        sf::Texture textureDeplacement; ///< Texture de déplacement

        /**
         * @brief Génère une cellule à dessiner
         * @param cell Cellule à dessiner
         * @param pos Position de la cellule
         * @param offsetData Données de décalage
         * @param color Couleur de la cellule
         */
        void generateCell(sf::RectangleShape& cell, const Position& pos, const OffsetData& offsetData, const sf::Color& color, float opacity = 1.0) const;
        
        /**
         * @brief Génère les cellules valides à dessiner (grille)
         * @param offsetData Données de décalage
         */
        void generateValidCells(const OffsetData& offsetData);

        /**
         * @brief Génère les zones d'arrivée à dessiner (cellules colorées)
         * @param offsetData Données de décalage
         */
        void generateArrivalZones(const OffsetData& offsetData);

        /**
         * @brief Génère les pièces à dessiner (formes)
         * @param offsetData Données de décalage
         */
        void generatePieces(const OffsetData& offsetData);

        /**
         * @brief Génère les opérateurs à dessiner (sprites)
         * @param offsetData Données de décalage
         */
        void generateOperators(const OffsetData& offsetData);      

        /**
         * @brief Génère une couleur aléatoire
         * @return Couleur aléatoire
         */
        sf::Color generateRandomColor() const;
};

#endif // GAME_VIEW_HPP