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

void OperateurRotation::mapPosition(Position &p) const {
    int x = p.getX();
    int y = p.getY();
    switch (sens) {
        case HORAIRE:
            p = Position(y, -x);
            break;
        case ANTI_HORAIRE:
            p = Position(-y, x);
            break;
    }
}

OrientationRotation OperateurRotation::getSens() const {
    return sens;
}