#include "../hpp/PieceOperateur.hpp"
#include "../hpp/OperateurDeplacement.hpp"
#include "../hpp/OperateurRotation.hpp"
#include "../hpp/OperateurSymetrie.hpp"

PieceOperateur::PieceOperateur(Piece &source, const Position &position) : source{source}, position{position} {}

const std::vector<Position>& PieceOperateur::getPositions() const {
    return source.getPositions();
}

void PieceOperateur::trigger(const Position &relativePos, Piece &origin, bool reverse) {
    if (relativePos == position) {
        origin.accept(*this, reverse);
    } else {
        source.trigger(relativePos, origin, reverse);
    }
}

void PieceOperateur::visit(PieceConcrete &p, bool reverse) const {
    for (Position &x : p.positions) mapPosition(x, reverse);
}

Position PieceOperateur::getPosition() const {
    return position;
}

void PieceOperateur::setPosition(const Position &newPosition) {
    position = newPosition;
}

PieceOperateur* PieceOperateur::getOperateur(const Position& position) const {
    if (this->position == position) {
        return (PieceOperateur*)this;
    }
    return source.getOperateur(position);
}

void PieceOperateur::addHistory(const Position &position) {
    history.push(position);
}

Position PieceOperateur::getLatestPosition() {
    if (history.empty()) {
        throw std::runtime_error("Pas de position précédente");
    }
    Position pos = history.top();
    history.pop();
    return pos;
}