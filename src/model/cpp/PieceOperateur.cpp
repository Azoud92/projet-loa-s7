#include "../hpp/PieceOperateur.hpp"
#include "../hpp/OperateurDeplacement.hpp"
#include "../hpp/OperateurRotation.hpp"
#include "../hpp/OperateurSymetrie.hpp"

PieceOperateur::PieceOperateur(Piece &source, const Position &position) : source{source}, position{position} {}

const std::vector<Position>& PieceOperateur::getPositions() const {
    return source.getPositions();
}

void PieceOperateur::trigger(const Position &relativePos, Piece &origin) {
    if (relativePos == position) {
        origin.accept(*this);
        setPosition(relativePos);
    } else {
        source.trigger(relativePos, origin);
    }
}

void PieceOperateur::visit(PieceConcrete &p) const {
    for (Position &x : p.positions) mapPosition(x);
}

void PieceOperateur::visit(OperateurDeplacement &o) const {
    mapPosition(o.position);
    o.source.accept(*this);
}

void PieceOperateur::visit(OperateurRotation &o) const {
    mapPosition(o.position);
    o.source.accept(*this);
}

void PieceOperateur::visit(OperateurSymetrie &o) const {
    mapPosition(o.position);
    o.source.accept(*this);
}

Position PieceOperateur::getPosition() const {
    return position;
}

void PieceOperateur::setPosition(const Position &newPosition) {
    position = newPosition;
}