#include "../hpp/GameView.hpp"

GameView::GameView(float width, float height)
    : width{width}, height{height}, cellSize{0} {
        if (!textureRotation.loadFromFile("src/res/img/rotation.png")) {
            throw std::runtime_error("Erreur lors du chargement de la texture de rotation.");
        }
        if (!textureSymmetry.loadFromFile("src/res/img/symmetry.png")) {
            throw std::runtime_error("Erreur lors du chargement de la texture de symétrie.");
        }
        if (!textureDeplacement.loadFromFile("src/res/img/deplacement.png")) {
            throw std::runtime_error("Erreur lors du chargement de la texture de déplacement.");
        }
    }

void GameView::setValidCells(const std::set<Position>& validCells) {
    this->validCells = validCells;
}

void GameView::setDrawablePieces(const std::vector<DrawablePiece>& drawablePieces) {
    this->drawablePieces = drawablePieces;    
}

void GameView::setDrawableOperators(const std::vector<DrawableOperator>& drawableOperators) {
    this->drawableOperators = drawableOperators;    
}

void GameView::setArrivalZones(const std::map<int, std::set<Position>>& newArrivalZones) {
    arrivalZones = newArrivalZones;

    // On garde les couleurs déjà utilisées
    std::set<sf::Color, ColorComparator> usedColors;
    for (const std::pair<const int, sf::Color>& pair : arrivalZoneColors) {
        const sf::Color& color = pair.second;
        usedColors.insert(color);
    }

    // Associe une couleur à chaque zone d'arrivée qui n'a pas encore de couleur
    for (const std::pair<const int, std::set<Position>>& pair : arrivalZones) {
        if (arrivalZoneColors.find(pair.first) == arrivalZoneColors.end()) {
            sf::Color color;
            do {
                color = generateRandomColor();
            } while (usedColors.find(color) != usedColors.end()); // On s'assure que la couleur n'est pas déjà utilisée

            arrivalZoneColors[pair.first] = color;
            usedColors.insert(color);
        }
    }
}

float GameView::getCellSize() const {
    return cellSize;
}

sf::Color GameView::getArrivalZoneColor(int pieceId) const {
    std::map<int, sf::Color>::const_iterator it = arrivalZoneColors.find(pieceId);
    if (it != arrivalZoneColors.end()) {
        return it->second;
    }

    // Si aucune zone d'arrivée n'est trouvée, on retourne une couleur par défaut (magenta)
    return DEFAULT_COLOR;
}

void GameView::draw(sf::RenderWindow& window) const {
    window.clear(BACKGROUND_COLOR);

    for (const sf::RectangleShape& cell : cells) {
        window.draw(cell);
    }

    for (const sf::RectangleShape& pieceShape : piecesShapes) {
        window.draw(pieceShape);
    }

    for (const sf::Sprite& operatorSprite : operatorsSprites) {
        window.draw(operatorSprite);
    }
}

void GameView::update() {
    OffsetData offsetData = calculateOffsets();
    generateValidCells(offsetData);
    generateArrivalZones(offsetData);
    generatePieces(offsetData);
    generateOperators(offsetData);
}

void GameView::resize(float width, float height) {
    this->width = width;
    this->height = height;
    update();
}

OffsetData GameView::calculateOffsets() const {
    int minX = 0;
    int minY = 0;
    int maxX = 0;
    int maxY = 0;

    for (const Position& pos : validCells) {
        minX = std::min(minX, pos.getX());
        minY = std::min(minY, pos.getY());
        maxX = std::max(maxX, pos.getX());
        maxY = std::max(maxY, pos.getY());
    }

    int gridWidth = maxX - minX + 1;
    int gridHeight = maxY - minY + 1;

    float offsetX = (width - cellSize * gridWidth) / 2;
    float offsetY = (height - cellSize * gridHeight) / 2;

    return {
        minX,
        minY,
        maxX,
        maxY,
        gridWidth,
        gridHeight,
        offsetX,
        offsetY
    };
}

void GameView::generateCell(sf::RectangleShape& cell, const Position& pos, const OffsetData& offsetData, const sf::Color& color, float opacity) const {
    cell.setSize(sf::Vector2f(cellSize, cellSize));
    cell.setPosition(offsetData.offsetX + (pos.getX() - offsetData.minX) * cellSize, 
                     offsetData.offsetY + (pos.getY() - offsetData.minY) * cellSize);
    sf::Color colorWithOpacity = color;
    colorWithOpacity.a = static_cast<sf::Uint8>(opacity * 255);
    cell.setFillColor(colorWithOpacity);
    cell.setOutlineColor(sf::Color::Black);
    cell.setOutlineThickness(1);
}

void GameView::generateValidCells(const OffsetData& offsetData) {
    cells.clear();

    cellSize = std::min(width / offsetData.gridWidth, height / offsetData.gridHeight) * 0.8f;

    for (const Position& pos : validCells) {
        sf::RectangleShape cell;
        generateCell(cell, pos, offsetData, sf::Color(173, 216, 230));
        cells.push_back(cell);
    }
}

void GameView::generateArrivalZones(const OffsetData& offsetData) {
    std::set<Position> processedPositions;
    for (const std::pair<const int, std::set<Position>>& zone : arrivalZones) {
        sf::Color zoneColor = arrivalZoneColors[zone.first];
        for (const Position& pos : zone.second) {
            if (processedPositions.find(pos) != processedPositions.end()) continue;
            sf::RectangleShape cell;
            generateCell(cell, pos, offsetData, zoneColor, 0.5);
            cells.push_back(cell);
            processedPositions.insert(pos);
        }
    }
}

void GameView::generatePieces(const OffsetData& offsetData) {
    piecesShapes.clear();

    // On crée les formes pour chaque pièce
    for (const DrawablePiece& piece : drawablePieces) {
        for (const Position& pos : piece.positions) {
            sf::RectangleShape shape(sf::Vector2f(cellSize, cellSize));
            shape.setPosition(
                offsetData.offsetX + (pos.getX() - offsetData.minX) * cellSize,
                offsetData.offsetY + (pos.getY() - offsetData.minY) * cellSize
            );
            shape.setFillColor(piece.color);
            shape.setOutlineColor(sf::Color::Black);
            shape.setOutlineThickness(1);
            piecesShapes.push_back(shape);
        }
    }
}

void GameView::generateOperators(const OffsetData& offsetData) {
    operatorsSprites.clear();

    for (const DrawableOperator& oper : drawableOperators) {
        sf::Sprite sprite;

        if (oper.type == "symmetry") {
            sprite.setTexture(textureSymmetry);
        } else if (oper.type == "deplacement") {
            sprite.setTexture(textureDeplacement);
        } else if (oper.type == "rotation") {
            sprite.setTexture(textureRotation);
        }

        sprite.setPosition(
            offsetData.offsetX + (oper.position.getX() - offsetData.minX) * cellSize + cellSize / 2,
            offsetData.offsetY + (oper.position.getY() - offsetData.minY) * cellSize + cellSize / 2
        );
        sprite.setScale(cellSize / sprite.getTexture()->getSize().x, cellSize / sprite.getTexture()->getSize().y);
        sprite.setOrigin(
            sprite.getTexture()->getSize().x / 2,
            sprite.getTexture()->getSize().y / 2
        );
        sprite.setRotation(oper.direction);

        if (oper.type == "rotation" && oper.direction == -90) {
            sprite.setScale(-sprite.getScale().x, sprite.getScale().y);
        }

        operatorsSprites.push_back(sprite);
    }
}

sf::Color GameView::generateRandomColor() const {
    sf::Color color;
    do {
        color = sf::Color(rand() % 206 + 50, rand() % 206 + 50, rand() % 206 + 50, 255);
    } while ((color.r < 50 && color.g < 50 && color.b < 50) ||
             (color.r > 205 && color.g > 205 && color.b > 205));
    return color;
}