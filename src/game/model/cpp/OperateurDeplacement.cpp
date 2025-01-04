#include "../hpp/OperateurDeplacement.hpp"
#include "../hpp/PieceOperateur.hpp"

OperateurDeplacement::OperateurDeplacement(Piece &source, const Position &position, OrientationDeplacement sens)
    : PieceOperateur{source, position}, sens{sens} {}

Position OperateurDeplacement::getLatestPosition() {
    return this->source.getLatestPosition();
}

void OperateurDeplacement::accept(const PieceOperateur &v, bool reverse) {
    v.visit(*this, reverse);
}

void OperateurDeplacement::addHistory(const Position &position) {
    this->source.addHistory(position);
}

void OperateurDeplacement::affiche() const {
    std::cout << "OperateurDeplacement : " << position << " sens = " << sens << std::endl;
    source.affiche();
}

void OperateurDeplacement::mapPosition(Position &p, bool reverse) const {
    switch (sens) {
        case NORD:
            reverse ? p.setY(p.getY() + 1) : p.setY(p.getY() - 1);
            break;
        case SUD:
            reverse ? p.setY(p.getY() - 1) : p.setY(p.getY() + 1);
            break;
        case EST:
            reverse ? p.setX(p.getX() - 1) : p.setX(p.getX() + 1);
            break;
        case OUEST:
            reverse ? p.setX(p.getX() + 1) : p.setX(p.getX() - 1);
            break;
    }
}

void OperateurDeplacement::visit(OperateurDeplacement &x, bool reverse) const {
    mapPosition(x.position, reverse);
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

std::string OperateurDeplacement::getType() const {
    return "deplacement";
}

int OperateurDeplacement::getDirection() const {
    switch (sens) {
        case EST: return 0;
        case SUD: return 90;
        case OUEST: return 180;
        case NORD: return 270;
    }
    return 0;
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

OrientationDeplacement OperateurDeplacement::stringToOrientationDeplacement(const std::string &orientation) {
    if (orientation == "NORD") {
        return NORD;
    } else if (orientation == "SUD") {
        return SUD;
    } else if (orientation == "EST") {
        return EST;
    } else if (orientation == "OUEST") {
        return OUEST;
    } else {
        throw std::invalid_argument("Orientation de déplacement invalide");
    }
}