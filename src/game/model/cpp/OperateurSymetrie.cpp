#include "../hpp/OperateurSymetrie.hpp"
#include "../hpp/PieceOperateur.hpp"

OperateurSymetrie::OperateurSymetrie(Piece &source, const Position &position, OrientationSymetrie sens)
    : PieceOperateur{source, position}, sens{sens} {}

Position OperateurSymetrie::getLatestPosition() {
    return this->source.getLatestPosition();
}

void OperateurSymetrie::accept(const PieceOperateur &v, bool reverse) {
    v.visit(*this, reverse);
}

void OperateurSymetrie::addHistory(const Position &position) {
    this->source.addHistory(position);
}

void OperateurSymetrie::affiche() const {
    std::cout << "OperateurSymetrie : Position : " << position << " Sens : " << sens << std::endl;
    source.affiche();
}

void OperateurSymetrie::mapPosition(Position &p, bool reverse) const {
    int x = reverse ? position.getX() - p.getX() : p.getX() - position.getX();
    int y = reverse ? position.getY() - p.getY() : p.getY() - position.getY();
    switch (sens) {
        case HORIZONTALE:
            if (reverse) {
                p.setX(position.getX() - x);
                p.setY(position.getY() + y);
            } else {
                p.setX(position.getX() + x);
                p.setY(position.getY() - y);
            }
            break;
        case VERTICALE:
            if (reverse) {
                p.setX(position.getX() + x);
                p.setY(position.getY() - y);
            } else {
                p.setX(position.getX() - x);
                p.setY(position.getY() + y);
            }
            break;
    }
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
                case NORD: case SUD: reverse ? x -= 2 : x += 2; break;
                case EST: case OUEST: break;
            }
            break;
        case VERTICALE:
            switch (x.getSens()) {
                case NORD: case SUD: break;
                case EST: case OUEST: reverse ? x -= 2 : x += 2; break;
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

std::string OperateurSymetrie::getType() const {
    return "symmetry";
}

int OperateurSymetrie::getDirection() const {
    return (sens == HORIZONTALE) ? 90 : 0;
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

OrientationSymetrie OperateurSymetrie::stringToOrientationSymetrie(const std::string &orientation) {
    if (orientation == "HORIZONTALE") {
        return HORIZONTALE;
    } else if (orientation == "VERTICALE") {
        return VERTICALE;
    } else {
        throw std::invalid_argument("Orientation de symétrie invalide");
    }
}