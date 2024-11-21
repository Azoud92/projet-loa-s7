#include "../hpp/OperateurSymetrie.hpp"

OperateurSymetrie::OperateurSymetrie(Piece &source, const Position &position, OrientationSymetrie sens)
    : PieceOperateur{source, position}, sens{sens} {}

void OperateurSymetrie::accept(const PieceOperateur &v) {
    v.visit(*this);
}

void OperateurSymetrie::visit(OperateurSymetrie &x) const {
    mapPosition(x.position);
    x.source.accept(*this);
}

void OperateurSymetrie::visit(OperateurDeplacement &x) const {
    mapPosition(x.position);
    switch (sens) {
        case HORIZONTALE:
            switch (x.getSens()) {
                case NORD: case SUD: x += 2; break;
                case EST: case OUEST: break;
            }
            break;
        case VERTICALE:
            switch (x.getSens()) {
                case NORD: case SUD: break;
                case EST: case OUEST: x += 2; break;
            }
            break;
    }
    x.source.accept(*this);
}

void OperateurSymetrie::visit(OperateurRotation &x) const {
    mapPosition(x.position);
    ++x;
    x.source.accept(*this);
}

void OperateurSymetrie::mapPosition(Position &p) const {
    int x = p.getX() - position.getX();
    int y = p.getY() - position.getY();
    switch (sens) {
        case HORIZONTALE:
            p = Position(position.getX() + x, position.getY() - y);
            break;
        case VERTICALE:
            p = Position(position.getX() - x, position.getY() + y);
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