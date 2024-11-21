#include "../hpp/OperateurRotation.hpp"

OperateurRotation::OperateurRotation(Piece &source, const Position &position, OrientationRotation sens)
    : PieceOperateur{source, position}, sens{sens} {}

void OperateurRotation::accept(const PieceOperateur &v) {
    v.visit(*this);
}

void OperateurRotation::visit(OperateurRotation &x) const {
    mapPosition(x.position);
    x.source.accept(*this);
}

void OperateurRotation::visit(OperateurDeplacement &x) const {
    mapPosition(x.position);
    if (sens == HORAIRE) {
        ++x;
    } else if (sens == ANTI_HORAIRE) {
        --x;
    }
    x.source.accept(*this);
}

void OperateurRotation::visit(OperateurSymetrie &x) const {
    mapPosition(x.position);
    ++x;
    x.source.accept(*this);
}

void OperateurRotation::mapPosition(Position &p) const {
    int x = p.getX() - position.getX();
    int y = p.getY() - position.getY();
    
    switch (sens) {
        case HORAIRE:
            p = Position(position.getX() - y, position.getY() + x);
            break;
        case ANTI_HORAIRE:
            p = Position(position.getX() + y, position.getY() - x);
            break;
    }
}

OrientationRotation OperateurRotation::getSens() const {
    return sens;
}

OperateurRotation& OperateurRotation::operator++() {
    switch (sens) {
        case HORAIRE:
            sens = ANTI_HORAIRE;
            break;
        case ANTI_HORAIRE:
            sens = HORAIRE;
            break;
    }
    return *this;
}

bool OperateurRotation::operationIsValid(const Plateau& plateau) const {
    std::vector<Position> newPositions;
    for (const auto &p : source.getPositions()) {
        Position newPosition = p;
        try{
            mapPosition(newPosition);
        } catch (std::exception &e) {
            return false;
        }
        newPositions.push_back(newPosition);
    }
    for (const auto &pos : newPositions) {
        if (!plateau.isPositionValid(pos) || (!plateau.isPositionEmpty(pos) && this->isNotInPiece(pos))){
            return false;
        }
    }
    return true;
}