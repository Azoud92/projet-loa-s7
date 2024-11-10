#include "../hpp/Plateau.hpp"

Plateau::Plateau(const std::set<Position>& validPositions,
                 const std::map<Position, Piece*>& piecesPositions,
                 const std::map<Piece*, std::set<Position>>& zonesArrivees,
                 int nbMouvementsMax)
    : validPositions{validPositions},
    piecesPositions{piecesPositions},
    zonesArrivees{zonesArrivees},
    nbMouvements{0},
    nbMouvementsMax{nbMouvementsMax} {
        // On vérifie que les positions des pièces et zones d'arrivée sont valides
        for (const auto& pair : piecesPositions) {
            const auto& position = pair.first;
            if (!isPositionValid(position)) {
                throw std::invalid_argument("Position de pièce non valide");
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
    return piecesPositions.find(position) == piecesPositions.end();
}

bool Plateau::isLevelCompleted() const {
    for (const auto& pair : zonesArrivees) {
        const auto& piece = pair.first;
        const auto& positions = pair.second;
        for (const auto& position : positions) {
            auto it = piecesPositions.find(position);
            if (it == piecesPositions.end() || it->second != piece) {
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