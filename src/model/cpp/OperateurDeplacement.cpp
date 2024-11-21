#include "../hpp/OperateurDeplacement.hpp"

OperateurDeplacement::OperateurDeplacement(Piece &source, const Position &position, OrientationDeplacement sens): PieceOperateur{source, position}, sens{sens} {}

void OperateurDeplacement::accept(const PieceOperateur &v) {
    v.visit(*this);
}

void OperateurDeplacement::visit(OperateurDeplacement &x) const {
    mapPosition(x.position);
    x.source.accept(*this);
}

void OperateurDeplacement::visit(OperateurRotation &x) const {
    mapPosition(x.position);
    x.source.accept(*this);
}

void OperateurDeplacement::visit(OperateurSymetrie &x) const {
    mapPosition(x.position);
    x.source.accept(*this);
}

void OperateurDeplacement::mapPosition(Position &p) const {
    switch (sens) {
        case NORD:
            p = Position(p.getX(), p.getY() - 1);
            break;
        case SUD:
            p = Position(p.getX(), p.getY() + 1);
            break;
        case EST:
            p = Position(p.getX() + 1, p.getY());
            break;
        case OUEST:
            p = Position(p.getX() - 1, p.getY());
            break;
    }
}

OrientationDeplacement OperateurDeplacement::getSens() const {
    return sens;
}

OperateurDeplacement& OperateurDeplacement::operator++() {
    switch (sens) {
        case NORD:
            sens = EST;
            break;
        case EST:
            sens = SUD;
            break;
        case SUD:
            sens = OUEST;
            break;
        case OUEST:
            sens = NORD;
            break;
    }
    return *this;
}

OperateurDeplacement& OperateurDeplacement::operator--() {
    switch (sens) {
        case NORD:
            sens = OUEST;
            break;
        case OUEST:
            sens = SUD;
            break;
        case SUD:
            sens = EST;
            break;
        case EST:
            sens = NORD;
            break;
    }
    return *this;
}

OperateurDeplacement& OperateurDeplacement::operator+=(int n) {
    for (int i = 0; i < n; ++i) {
        ++(*this);
    }
    return *this;
}

bool OperateurDeplacement::operationIsValid(const Plateau& plateau) const {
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