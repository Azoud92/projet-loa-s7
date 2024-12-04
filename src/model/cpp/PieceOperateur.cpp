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
        setPosition(relativePos);
    } else {
        source.trigger(relativePos, origin, reverse);
    }
}

void PieceOperateur::visit(PieceConcrete &p, bool reverse) const {
    for (Position &x : p.positions) mapPosition(x, reverse);
    for (const Position &x : p.getPositions()) std::cout << x << std::endl;
}

void PieceOperateur::visit(OperateurDeplacement &o, bool reverse) const {
    mapPosition(o.position, reverse);
    o.source.accept(*this, reverse);
    for (const Position &x : o.source.getPositions()) std::cout << x << std::endl;
}

void PieceOperateur::visit(OperateurRotation &o, bool reverse) const {
    mapPosition(o.position, reverse);
    o.source.accept(*this, reverse);
}

void PieceOperateur::visit(OperateurSymetrie &o, bool reverse) const {
    mapPosition(o.position, reverse);
    o.source.accept(*this, reverse);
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

bool PieceOperateur::isNotInPiece(const Position &position) const {
    const std::vector<Position>& positions = source.getPositions();
    for(const Position& pos : positions) {
        if (pos == position) {
            return false;
        }
    }
    return true;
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