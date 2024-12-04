#include "../hpp/Plateau.hpp"
#include "../hpp/PieceOperateur.hpp"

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
