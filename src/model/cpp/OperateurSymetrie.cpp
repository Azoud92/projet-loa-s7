#include "../hpp/OperateurSymetrie.hpp"

OperateurSymetrie::OperateurSymetrie(Piece &source, const Position &position, OrientationSymetrie sens)
    : PieceOperateur{source, position}, sens{sens} {}

void OperateurSymetrie::accept(const PieceOperateur &v, bool reverse) {
    v.visit(*this, reverse);
}

void OperateurSymetrie::visit(OperateurSymetrie &x, bool reverse) const {
    mapPosition(x.position, reverse);
    x.source.accept(*this, reverse);
}

void OperateurSymetrie::visit(OperateurDeplacement &x, bool reverse) const {
    mapPosition(x.position, reverse);
    switch (sens) {
        case HORIZONTALE:
            switch (x.getSens()) {
                case NORD: case SUD: reverse ? x-=2 : x+=2; break;
                case EST: case OUEST: break;
            }
            break;
        case VERTICALE:
            switch (x.getSens()) {
                case NORD: case SUD: break;
                case EST: case OUEST: reverse ? x-=2 : x+=2; break;
            }
            break;
    }
    x.source.accept(*this);
}

void OperateurSymetrie::visit(OperateurRotation &x, bool reverse) const {
    mapPosition(x.position, reverse);
    ++x;
    x.source.accept(*this, reverse);
}

void OperateurSymetrie::mapPosition(Position &p, bool reverse) const {
    int x = reverse ? position.getX() - p.getX() : p.getX() - position.getX();
    int y = reverse ? position.getY() - p.getY() : p.getY() - position.getY();
    switch (sens) {
        case HORIZONTALE:
            if (reverse) {
                p = Position(position.getX() - x, position.getY() + y);
            } else {
                p = Position(position.getX() + x, position.getY() - y);
            }
            break;
        case VERTICALE:
            if (reverse) {
                p = Position(position.getX() + x, position.getY() - y);
            } else {
                p = Position(position.getX() - x, position.getY() + y);
            }
            break;
    }
}

OrientationSymetrie OperateurSymetrie::getSens() const {
    return sens;
}

OperateurSymetrie& OperateurSymetrie::operator++() {
    switch (sens) {
        case HORIZONTALE:
            sens = VERTICALE;
            break;
        case VERTICALE:
            sens = HORIZONTALE;
            break;
    }
    return *this;
}

bool OperateurSymetrie::operationIsValid(const Plateau& plateau) const {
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

void OperateurSymetrie::addHistory(const Position &position) {
    this->source.addHistory(position);
}

Position OperateurSymetrie::getLatestPosition() {
    return this->source.getLatestPosition();
}