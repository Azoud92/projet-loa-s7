#include "../hpp/OperateurDeplacement.hpp"

OperateurDeplacement::OperateurDeplacement(Piece &source, const Position &position, OrientationDeplacement sens): PieceOperateur{source, position}, sens{sens} {}

void OperateurDeplacement::accept(const PieceOperateur &v) {
    v.visit(*this);
}

void OperateurDeplacement::visit(OperateurDeplacement &x) const {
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