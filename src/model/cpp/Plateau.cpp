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
        for (const auto& piece : pieces) {
            for (const auto& position : piece->getPositions()) {
                if (!isPositionValid(position)) {
                    throw std::invalid_argument("Position de pièce non valide");
                }
            }
        }
        for (const auto& pair : zonesArrivees) {
            const auto& positions = pair.second;
            for (const auto& position : positions) {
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
    for (const auto& piece : pieces) {
        for (const auto& piecePosition : piece->getPositions()) {
            if (piecePosition == position) {
                return false;
            }
        }
    }
    return true;
}

bool Plateau::isLevelCompleted() const {
    for (const auto& pair : zonesArrivees) {
        const auto& piece = pair.first;
        const auto& positions = pair.second;
        for (const auto& position : positions) {
            bool found = false;
            for (const auto& piecePosition : piece->getPositions()) {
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
    for (const auto& piece : pieces) {
        auto* op = piece->getOperateur(position);
        if (op != nullptr) {
            return op;
        }
    }
    return nullptr;
}

bool Plateau::isInArrivalZone(const Position& position) const {
    for (const auto& pair : zonesArrivees) {
        const auto& positions = pair.second;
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