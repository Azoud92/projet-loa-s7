#include "../hpp/GameController.hpp"
#include <climits>

GameController::GameController(Plateau& plateau, GameView& gameView, GameUI& gameUI)
    : plateau{plateau}, gameView{gameView}, gameUI{gameUI} {
        updateGameView();
        updateGameUI();
    }

void GameController::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
        window.close();
    }
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R) {
        plateau.undo();
        gameUI.maxMovesNotReached();
        updateGameView();
        updateGameUI();
    }
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        sf::Vector2f worldPos = window.mapPixelToCoords(mousePos);
        handlePieceClick(worldPos);        
    }
}

void GameController::updateGameUI() {
    gameUI.setLevelText("Niveau " + std::to_string(plateau.getLevelNumber()));
    gameUI.setMovesText("Mouvements : " + std::to_string(plateau.getNbMoves()) + "/" + std::to_string(plateau.getNbMovesMax()));
    gameUI.update();
}

void GameController::updateGameView() {
    // Mise à jour des positions valides
    gameView.setValidCells(plateau.getValidPositions());

    // Mise à jour des zones d'arrivée
    std::map<int, std::set<Position>> arrivalZones;
    const std::map<Piece*, std::set<Position>>& modelArrivalZones = plateau.getArrivalZones();
    for (std::map<Piece*, std::set<Position>>::const_iterator it = modelArrivalZones.begin(); it != modelArrivalZones.end(); ++it) {
        Piece* piece = it->first;
        const std::set<Position>& positions = it->second;
        if (pieceToId.find(piece) == pieceToId.end()) {
            pieceToId[piece] = nextId++;
        }
        arrivalZones[pieceToId[piece]] = positions;
    }
    gameView.setArrivalZones(arrivalZones);

    // Mise à jour des pièces dessinables
    std::vector<DrawablePiece> drawablePieces;
    const std::vector<Piece*>& modelPieces = plateau.getPieces();
    for (std::vector<Piece*>::const_iterator it = modelPieces.begin(); it != modelPieces.end(); ++it) {
        Piece* piece = *it;
        if (pieceToId.find(piece) == pieceToId.end()) {
            pieceToId[piece] = nextId++;
        }
        DrawablePiece dp = {
            pieceToId[piece],
            piece->getPositions(),
            gameView.getArrivalZoneColor(pieceToId[piece])
        };
        drawablePieces.push_back(dp);
    }
    gameView.setDrawablePieces(drawablePieces);

    // Mise à jour des opérateurs dessinables
    std::vector<DrawableOperator> drawableOperators;
    for (std::vector<Piece*>::const_iterator it = modelPieces.begin(); it != modelPieces.end(); ++it) {
        Piece* piece = *it;
        const std::vector<Position>& positions = piece->getPositions();
        for (std::vector<Position>::const_iterator posIt = positions.begin(); posIt != positions.end(); ++posIt) {
            const Position& pos = *posIt;
            PieceOperateur* pieceOp = piece->getOperateur(pos);
            if (pieceOp) {
                DrawableOperator op = {
                    pos,
                    pieceOp->getType(),
                    pieceOp->getDirection()
                };
                drawableOperators.push_back(op);
            }
        }
    }
    gameView.setDrawableOperators(drawableOperators);

    // Mise à jour complète de la vue
    gameView.update();
}

void GameController::handlePieceClick(const sf::Vector2f& position) {
    if (plateau.isMaxMovesReached()) {
        return;
    }
    gameUI.maxMovesNotReached();

    // On récupère les données d'offset depuis la vue
    OffsetData offsetData = gameView.calculateOffsets();
    float cellSize = gameView.getCellSize();

    float adjustedX = (position.x - offsetData.offsetX) / cellSize + offsetData.minX;
    float adjustedY = (position.y - offsetData.offsetY) / cellSize + offsetData.minY;

    Position clickedPosition(static_cast<int>(adjustedX), static_cast<int>(adjustedY));

    // On vérifie si le clic tombe dans une cellule occupée par une pièce
    const std::vector<Piece*>& pieces = plateau.getPieces();
    for (std::vector<Piece*>::const_iterator it = pieces.begin(); it != pieces.end(); ++it) {
        Piece* piece = *it;
        const std::vector<Position>& positions = piece->getPositions();
        for (std::vector<Position>::const_iterator posIt = positions.begin(); posIt != positions.end(); ++posIt) {
            if (*posIt == clickedPosition && piece->getOperateur(*posIt) != nullptr) {
                piece->trigger(*posIt);
                plateau.addHistory(piece);
                piece->addHistory(*posIt);
                plateau.incrementNbMoves();
                plateau.verify();

                // Met à jour la vue et l'UI
                updateGameView();
                if (plateau.isMaxMovesReached()) {
                    gameUI.maxMovesReached();
                }
                updateGameUI();
                return;
            }
        }
    }
}