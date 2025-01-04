#include "../hpp/PieceOperateur.hpp"
#include "../hpp/OperateurDeplacement.hpp"
#include "../hpp/OperateurRotation.hpp"
#include "../hpp/OperateurSymetrie.hpp"

PieceOperateur::PieceOperateur(Piece &source, const Position &position)
    : source{source}, position{position} {}

PieceOperateur::~PieceOperateur() {
    delete &source;
}

void PieceOperateur::trigger(const Position &relativePos, Piece &origin, bool reverse) {
    if (relativePos == position) {
        origin.accept(*this, reverse);
    } else {
        source.trigger(relativePos, origin, reverse);
    }
}

const std::vector<Position>& PieceOperateur::getPositions() const {
    return source.getPositions();
}

Position PieceOperateur::getLatestPosition() {
    if (history.empty()) {
        throw std::runtime_error("Pas de position précédente");
    }
    Position pos = history.top();
    history.pop();
    return pos;
}

PieceOperateur* PieceOperateur::getOperateur(const Position& position) const {
    if (this->position == position) {
        return (PieceOperateur*) this;
    }
    return source.getOperateur(position);
}

void PieceOperateur::addHistory(const Position &position) {
    history.push(position);
}

void PieceOperateur::visit(PieceConcrete &p, bool reverse) const {
    for (Position &x : p.positions) mapPosition(x, reverse);
}

Position PieceOperateur::getOperatorPosition() const {
    return position;
}

void PieceOperateur::setOperatorPosition(const Position &newPosition) {
    position = newPosition;
}