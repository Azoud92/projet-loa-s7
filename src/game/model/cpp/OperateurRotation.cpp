#include "../hpp/OperateurRotation.hpp"
#include "../hpp/PieceOperateur.hpp"

OperateurRotation::OperateurRotation(Piece &source, const Position &position, OrientationRotation sens)
    : PieceOperateur{source, position}, sens{sens} {}

Position OperateurRotation::getLatestPosition() {
    return this->source.getLatestPosition();
}

void OperateurRotation::accept(const PieceOperateur &v, bool reverse) {
    v.visit(*this, reverse);
}

void OperateurRotation::addHistory(const Position &position) {
    this->source.addHistory(position);
}

void OperateurRotation::affiche() const {
    std::cout << "OperateurRotation : " << position << " sens = " << sens << std::endl;
    source.affiche();
}

void OperateurRotation::mapPosition(Position &p, bool reverse) const {
    int x = p.getX() - position.getX();
    int y = p.getY() - position.getY();
    
    switch (sens) {
        case HORAIRE:
            if (reverse) {
                p.setX(position.getX() + y);
                p.setY(position.getY() - x);
            } else {
                p.setX(position.getX() - y);
                p.setY(position.getY() + x);
            }
            break;
        case ANTI_HORAIRE:
            if (reverse) {
                p.setX(position.getX() - y);
                p.setY(position.getY() + x);
            } else {
                p.setX(position.getX() + y);
                p.setY(position.getY() - x);
            }
            break;
    }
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
        reverse ? ++x : --x;
    }
    x.source.accept(*this, reverse);
}

void OperateurRotation::visit(OperateurSymetrie &x, bool reverse) const {
    mapPosition(x.position, reverse);
    ++x;
    x.source.accept(*this, reverse);
}

std::string OperateurRotation::getType() const {
    return "rotation";
}

int OperateurRotation::getDirection() const {
    return (sens == HORAIRE) ? 90 : -90;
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

OrientationRotation OperateurRotation::stringToOrientationRotation(const std::string &orientation) {
    if (orientation == "HORAIRE") {
        return HORAIRE;
    } else if (orientation == "ANTI_HORAIRE") {
        return ANTI_HORAIRE;
    } else {
        throw std::invalid_argument("Orientation de rotation invalide");
    }
}