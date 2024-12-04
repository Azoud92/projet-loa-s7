#include "../hpp/OperateurRotation.hpp"

OperateurRotation::OperateurRotation(Piece &source, const Position &position, OrientationRotation sens)
    : PieceOperateur{source, position}, sens{sens} {}

void OperateurRotation::accept(const PieceOperateur &v, bool reverse) {
    v.visit(*this, reverse);
}

void OperateurRotation::visit(OperateurRotation &x, bool reverse) const {
    mapPosition(x.position, reverse);
    x.source.accept(*this, reverse);
}

void OperateurRotation::visit(OperateurDeplacement &x, bool reverse) const {
    mapPosition(x.position, reverse);
    if (sens == HORAIRE) {
        reverse ? --x : ++x;
    } else if (sens == ANTI_HORAIRE) {
         reverse ? ++x :--x;
    }
    x.source.accept(*this, reverse);
}

void OperateurRotation::visit(OperateurSymetrie &x, bool reverse) const {
    mapPosition(x.position, reverse);
    ++x;
    x.source.accept(*this, reverse);
}

void OperateurRotation::mapPosition(Position &p, bool reverse) const {
    int x = p.getX() - position.getX();
    int y = p.getY() - position.getY();
    
    switch (sens) {
        case HORAIRE:
            if (reverse) {
                p = Position(position.getX() + y, position.getY() - x);
            } else {
                p = Position(position.getX() - y, position.getY() + x);
            }
            break;
        case ANTI_HORAIRE:
            if (reverse) {
                p = Position(position.getX() - y, position.getY() + x);
            } else {
                p = Position(position.getX() + y, position.getY() - x);
            }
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
    for (const Position &p : source.getPositions()) {
        Position newPosition = p;
        try{
            mapPosition(newPosition);
        } catch (std::exception &e) {
            return false;
        }
        newPositions.push_back(newPosition);
    }
    for (const Position &pos : newPositions) {
        if (!plateau.isPositionValid(pos) || (!plateau.isPositionEmpty(pos) && this->isNotInPiece(pos))){
            return false;
        }
    }
    return true;
}

void OperateurRotation::addHistory(const Position &position) {
    this->source.addHistory(position);
}

Position OperateurRotation::getLatestPosition() {
    return this->source.getLatestPosition();
}