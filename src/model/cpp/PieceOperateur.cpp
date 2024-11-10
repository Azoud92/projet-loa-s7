#include "../hpp/PieceOperateur.hpp"

PieceOperateur::PieceOperateur(Piece &source, const Position &position) : source{source}, position{position} {}

const std::vector<Position>& PieceOperateur::getPositions() const {
    return source.getPositions();
}

void PieceOperateur::trigger(const Position &relativePos, Piece &origin) {
    if (relativePos == position) origin.accept(*this);
    else source.trigger(relativePos, origin);
}

void PieceOperateur::visit(PieceConcrete &p) const {
    for (Position &x : p.positions) mapPosition(x);
}