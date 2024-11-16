#include "../hpp/OperateurDeplacement.hpp"
#include "../hpp/OperateurRotation.hpp"
#include "../hpp/OperateurSymetrie.hpp"

OperateurDeplacement::OperateurDeplacement(Piece &source, const Position &position, OrientationDeplacement sens): PieceOperateur{source, position}, sens{sens} {}

void OperateurDeplacement::accept(const PieceOperateur &v) {
    v.visit(*this);
}

void OperateurDeplacement::visit(OperateurDeplacement &x) const {
    mapPosition(x.position);
    x.source.accept(*this);
}

void OperateurDeplacement::visit(OperateurRotation &x) const {
}

void OperateurDeplacement::visit(OperateurSymetrie &x) const {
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