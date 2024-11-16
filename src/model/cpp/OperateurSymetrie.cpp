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

void OperateurSymetrie::mapPosition(Position &p) const {
    int x = p.getX();
    int y = p.getY();
    switch (sens) {
        case HORIZONTALE:
            p = Position(x, -y);
            break;
        case VERTICALE:
            p = Position(-x, y);
            break;
    }
}

OrientationSymetrie OperateurSymetrie::getSens() const {
    return sens;
}