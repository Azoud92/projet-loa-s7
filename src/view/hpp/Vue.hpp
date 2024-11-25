#ifndef VUE_HPP
#define VUE_HPP

#include <SFML/Graphics.hpp>
#include "../../model/hpp/Plateau.hpp"

class Vue {
public:
    Vue(Plateau& plateau, float width, float height);
    void dessiner(sf::RenderWindow& window);
    void mettreAJour();
    int getTileSize() const;
    int getMarginLeft() const;
    int getMarginTop() const;

private:
    Plateau& plateau;
    float width, height;
    sf::VertexArray trame;
    std::vector<sf::RectangleShape> cases;
    std::vector<sf::RectangleShape> piecesShapes;
    std::vector<sf::Sprite> piecesSprites;
    sf::Texture texture_rouge;
    sf::Texture texture_deplacement;
    sf::Texture texture_rotation;
    sf::Texture texture_symetrie;
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
    std::map<Piece*, sf::Color> pieceColors;
    int TILE_SIZE = 64;
    int MARGIN_LEFT = 100, MARGIN_TOP = 100;
};

#endif // VUE_HPP