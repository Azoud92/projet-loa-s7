#include "../hpp/Plateau.hpp"

#include "../../../utils/hpp/json.hpp"
#include <fstream>
#include "../hpp/OperateurDeplacement.hpp"
#include "../hpp/OperateurRotation.hpp"
#include "../hpp/OperateurSymetrie.hpp"

using json = nlohmann::json;

Plateau::Plateau(const std::set<Position>& validPositions,
                 const std::map<Piece*, std::set<Position>>& arrivalZones,
                 const std::vector<Piece*>& pieces,
                 int nbMovesMax,
                 int levelNumber)
    : validPositions{validPositions},
      arrivalZones{arrivalZones},
      pieces{pieces},
      nbMoves{0},
      nbMovesMax{nbMovesMax},
      levelNumber{levelNumber} {
    for (const Piece* piece : pieces) {
        validatePositions(piece->getPositions());
    }
    for (const std::pair<Piece *const, std::set<Position>>& pair : arrivalZones) {
        validatePositions(std::vector<Position>(pair.second.begin(), pair.second.end()));
    }
}

Plateau::~Plateau() {
    for (Piece* piece : pieces) {
        delete piece;
    }
}

bool Plateau::isPositionValid(const Position &position) const {
    return validPositions.find(position) != validPositions.end();
}

bool Plateau::isPositionEmpty(const Position& position) const {
    for (const Piece* piece : pieces) {
        for (const Position& piecePosition : piece->getPositions()) {
            if (piecePosition == position) {
                return false;
            }
        }
    }
    return true;
}

bool Plateau::isLevelCompleted() const {
    for (const std::pair<Piece *const, std::set<Position>>& pair : arrivalZones) {
        const Piece* piece = pair.first;
        const std::set<Position>& positions = pair.second;
        for (const Position& position : positions) {
            if (std::find(piece->getPositions().begin(), piece->getPositions().end(), position) == piece->getPositions().end()) {
                return false;
            }
        }
    }
    return true;
}

bool Plateau::isMaxMovesReached() const {
    return nbMoves >= nbMovesMax;
}

bool Plateau::isPositionOccupiedByPiece(const Position& pos, const Piece* currentPiece) const {
    for (const Piece* piece : pieces) {
        if (piece != currentPiece) {
            for (const Position& piecePos : piece->getPositions()) {
                if (piecePos == pos) {
                    return true;
                }
            }
        }
    }
    return false;
}

int Plateau::getNbMoves() const {
    return nbMoves;
}

int Plateau::getNbMovesMax() const {
    return nbMovesMax;
}

int Plateau::getLevelNumber() const {
    return levelNumber;
}

const std::set<Position>& Plateau::getValidPositions() const {
    return validPositions;
}

const std::vector<Piece*>& Plateau::getPieces() const {
    return pieces;
}

PieceOperateur* Plateau::getOperateurAtPosition(const Position& position) const {
    for (const Piece* piece : pieces) {
        if (PieceOperateur* operateur = piece->getOperateur(position)) {
            return operateur;
        }
    }
    return nullptr;
}

bool Plateau::isInArrivalZone(const Position& position) const {
    for (const std::pair<Piece *const, std::set<Position>>& pair : arrivalZones) {
        if (pair.second.find(position) != pair.second.end()) {
            return true;
        }
    }
    return false;
}

const std::map<Piece*, std::set<Position>>& Plateau::getArrivalZones() const {
    return arrivalZones;
}

void Plateau::incrementNbMoves() {
    nbMoves++;
    notifyAll();
}

void Plateau::undo() {
    if (history.empty()) return;
    Piece* piece = history.top();
    piece->trigger(piece->getLatestPosition(), true);
    history.pop();
    nbMoves--;
    notifyAll();
}

void Plateau::addHistory(Piece* piece) {
    history.push(piece);
    notifyAll();
}

void Plateau::verify() {
    for (Piece* piece : pieces) {
        for (const Position& pos : piece->getPositions()) {
            if (!isPositionValid(pos) || isPositionOccupiedByPiece(pos, piece)) {
                undo();
                return;
            }
        }
    }
    notifyAll();
}

Plateau Plateau::loadFromJSON(const std::string& levelFile, int levelNumber) {
    std::ifstream file(levelFile);
    if (!file.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir le fichier de niveau.");
    }

    json jsonLevel;
    file >> jsonLevel;

    std::set<Position> validPositions;
    for (const nlohmann::json_abi_v3_11_3::json& pos : jsonLevel["positionsValides"]) {
        validPositions.emplace(pos["x"], pos["y"]);
    }

    std::map<Piece*, std::set<Position>> arrivalZones;
    std::vector<Piece*> pieces;

    for (const nlohmann::json_abi_v3_11_3::json& pieceJson : jsonLevel["pieces"]) {
        std::vector<Position> positions;
        for (const nlohmann::json_abi_v3_11_3::json& pos : pieceJson["positions"]) {
            positions.emplace_back(pos["x"], pos["y"]);
        }

        Piece* piece = new PieceConcrete(positions);

        if (pieceJson.contains("operateurs")) {
            for (const nlohmann::json_abi_v3_11_3::json& operateurJson : pieceJson["operateurs"]) {
                Position position(operateurJson["position"]["x"], operateurJson["position"]["y"]);
                std::string type = operateurJson["type"];
                if (type == "deplacement") {
                    OrientationDeplacement sens = OperateurDeplacement::stringToOrientationDeplacement(operateurJson["sens"]);
                    piece = new OperateurDeplacement(*piece, position, sens);
                } else if (type == "rotation") {
                    OrientationRotation sens = OperateurRotation::stringToOrientationRotation(operateurJson["sens"]);
                    piece = new OperateurRotation(*piece, position, sens);
                } else if (type == "symetrie") {
                    OrientationSymetrie sens = OperateurSymetrie::stringToOrientationSymetrie(operateurJson["sens"]);
                    piece = new OperateurSymetrie(*piece, position, sens);
                }
            }
        }

        pieces.push_back(piece);

        if (pieceJson.contains("zonesArrivees")) {
            std::set<Position> zones;
            for (const nlohmann::json_abi_v3_11_3::json& zone : pieceJson["zonesArrivees"]) {
                zones.emplace(zone["x"], zone["y"]);
            }
            arrivalZones[piece] = zones;
        }
    }

    return Plateau(validPositions, arrivalZones, pieces, jsonLevel["nbMovesMax"], levelNumber);
}

void Plateau::validatePositions(const std::vector<Position>& positions) const {
    for (const Position& position : positions) {
        if (!isPositionValid(position)) {
            throw std::invalid_argument("Position non valide");
        }
    }
}