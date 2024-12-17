#include "../hpp/Plateau.hpp"
#include <fstream>
#include "../../utils/hpp/json.hpp"

using json = nlohmann::json;


Plateau::Plateau(const std::set<Position>& validPositions,
                 const std::map<Piece*, std::set<Position>>& zonesArrivees,
                 const std::vector<Piece*>& pieces,
                 int nbMouvementsMax)
    : validPositions{validPositions},
    zonesArrivees{zonesArrivees},
    pieces{pieces},
    nbMouvements{0},
    nbMouvementsMax{nbMouvementsMax} {
        // On vérifie que les positions des pièces et zones d'arrivée sont valides
        for (const Piece*  piece : pieces) {
            const std::vector<Position>& piecePositions = piece->getPositions();
            for (const Position& position : piecePositions) {
                if (!isPositionValid(position)) {
                    throw std::invalid_argument("Position de pièce non valide");
                }
            }
        }
        for (const std::pair<Piece* const, std::set<Position>>& pair : zonesArrivees) {
            const std::set<Position>& positions = pair.second;
            for (const Position& position : positions) {
                if (!isPositionValid(position)) {
                    throw std::invalid_argument("Position de zone d'arrivée non valide");
                }
            }
        }
    }

bool Plateau::isPositionValid(const Position &position) const {
    return validPositions.find(position) != validPositions.end();
}

bool Plateau::isPositionEmpty(const Position &position) const {
    for (const Piece* piece : pieces) {
        const std::vector<Position>& piecePositions = piece->getPositions();
        for (const Position& piecePosition : piecePositions) {
            if (piecePosition == position) {
                return false;
            }
        }
    }
    return true;
}

bool Plateau::isLevelCompleted() const {
    for (const std::pair<Piece* const, std::set<Position>>& pair : zonesArrivees) {
        const Piece* piece = pair.first;
        const std::set<Position>& positions = pair.second;
        for (const Position& position : positions) {
            bool found = false;
            const std::vector<Position>& piecePositions = piece->getPositions();
            for (const Position& piecePosition : piecePositions) {
                if (piecePosition == position) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                return false;
            }
        }
    }
    return true;
}

int Plateau::getNbMouvements() const {
    return nbMouvements;
}

int Plateau::getNbMouvementsMax() const {
    return nbMouvementsMax;
}

const std::set<Position>& Plateau::getValidPositions() const {
    return validPositions;
}

const std::vector<Piece*>& Plateau::getPieces() const {
    return pieces;
}

PieceOperateur* Plateau::getOperateurAtPosition(const Position& position) const {
    for (Piece* piece : pieces) {
        PieceOperateur* op = piece->getOperateur(position);
        if (op != nullptr) {
            return op;
        }
    }
    return nullptr;
}

bool Plateau::isInArrivalZone(const Position& position) const {
    for (const std::pair<Piece* const, std::set<Position>>& pair : zonesArrivees) {
        const std::set<Position>& positions = pair.second;
        if (positions.find(position) != positions.end()) {
            return true;
        }
    }
    return false;
}

const std::map<Piece*, std::set<Position>>& Plateau::getZonesArrivees() const {
    return zonesArrivees;
}

void Plateau::incrementNbMouvements() {
    nbMouvements++;
}

bool Plateau::maxMouvementsReached() const {
    return nbMouvements >= nbMouvementsMax;
}

void Plateau::undo() {
    if (history.empty()) {
        return;
    }
    Piece* piece = history.top();
    Position p = piece->getLatestPosition();
    piece->trigger(p, true);
    history.pop();
    nbMouvements--;

}


void Plateau::addHistory(Piece* piece) {
    history.push(piece);
}


void Plateau::verify(){
    for (Piece* piece : pieces){
        for (const Position& pos : piece->getPositions()){
            if (!isPositionValid(pos) || isPositionOccupiedByPiece(pos, piece)){
                undo();
                return;
            }
        }
    }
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

Plateau Plateau::chargerDepuisJson(const std::string& fichierNiveau) {
    std::ifstream fichier(fichierNiveau);
    if (!fichier.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir le fichier de niveau");
    }

    json niveauJson;
    fichier >> niveauJson;

    std::set<Position> positionsValides;
    for (const auto& pos : niveauJson["positionsValides"]) {
        positionsValides.insert(Position(pos["x"], pos["y"]));
    }

    std::map<Piece*, std::set<Position>> zonesArrivees;
    std::vector<Piece*> pieces;

    for (const auto& pieceJson : niveauJson["pieces"]) {
        std::vector<Position> positions;
        for (const auto& pos : pieceJson["positions"]) {
            positions.push_back(Position(pos["x"], pos["y"]));
        }

        Piece* piece = new PieceConcrete(positions);

        if (pieceJson.contains("operateurs")) {
            for (const auto& operateurJson : pieceJson["operateurs"]) {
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
            for (const auto& zone : pieceJson["zonesArrivees"]) {
                zones.insert(Position(zone["x"], zone["y"]));
            }
            zonesArrivees[piece] = zones;
        }
    }

    return Plateau(positionsValides, zonesArrivees, pieces, niveauJson["nbMouvementsMax"]);
}