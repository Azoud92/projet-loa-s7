#include "../hpp/OperateurDeplacement.hpp"

OperateurDeplacement::OperateurDeplacement(Piece &source, const Position &position, OrientationDeplacement sens): PieceOperateur{source, position}, sens{sens} {}

void OperateurDeplacement::accept(const PieceOperateur &v, bool reverse) {
    v.visit(*this, reverse);
}

void OperateurDeplacement::visit(OperateurDeplacement &x, bool reverse) const {
    std::cout << "Avant mapPosition : " << x.position << std::endl;
    mapPosition(x.position, reverse);
    std::cout << "Après mapPosition : " << x.position << std::endl;
    x.source.accept(*this, reverse);
}

void OperateurDeplacement::visit(OperateurRotation &x, bool reverse) const {
    mapPosition(x.position, reverse);
    x.source.accept(*this, reverse);
}

void OperateurDeplacement::visit(OperateurSymetrie &x, bool reverse) const {
    mapPosition(x.position, reverse);
    x.source.accept(*this, reverse);
}

void OperateurDeplacement::mapPosition(Position &p, bool reverse) const {
    std::cout << " OPERATEUR DEPLACEMENT Avant mapPosition : " << p.getX() << ", " << p.getY() 
              << ", sens = " << sens << ", reverse = " << reverse << std::endl;
    switch (sens) {
        case NORD:
            p = reverse ? Position(p.getX(), p.getY() + 1) : Position(p.getX(), p.getY() - 1);
            break;
        case SUD:
            p = reverse ? Position(p.getX(), p.getY() - 1) : Position(p.getX(), p.getY() + 1);
            break;
        case EST:
            p = reverse ? Position(p.getX() - 1, p.getY()) : Position(p.getX() + 1, p.getY());
            break;
        case OUEST:
            p = reverse ? Position(p.getX() + 1, p.getY()) : Position(p.getX() - 1, p.getY());
            break;
    }
    std::cout << "Après mapPosition : " << p.getX() << ", " << p.getY() << std::endl;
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

OperateurDeplacement& OperateurDeplacement::operator-=(int n) {
    for (int i = 0; i < n; ++i) {
        --(*this);
    }
    return *this;
}

bool OperateurDeplacement::operationIsValid(const Plateau& plateau) const {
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

void OperateurDeplacement::addHistory(const Position &position) {
    this->source.addHistory(position);
}

Position OperateurDeplacement::getLatestPosition() {
    return this->source.getLatestPosition();
}