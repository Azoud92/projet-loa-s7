#include "../hpp/PieceConcrete.hpp"
#include "../hpp/PieceOperateur.hpp"

PieceConcrete::PieceConcrete(const std::vector<Position>& positions) : positions{positions} {}

const std::vector<Position>& PieceConcrete::getPositions() const {
    return positions;
}

void PieceConcrete::trigger(const Position &position, Piece &origin, bool reverse) {}

void PieceConcrete::accept(const PieceOperateur &v, bool reverse) {
    std::cout << "PieceConcrete::accept" << std::endl;
    v.visit(*this, reverse);
}

PieceOperateur* PieceConcrete::getOperateur(const Position& position) const {
    return nullptr;
}

void PieceConcrete::addHistory(const Position &position) {
    history.push(position);
}

Position PieceConcrete::getLatestPosition() {
    if (history.empty()) {
        throw std::runtime_error("Pas de position précédente");
    }
    Position pos = history.top();
    history.pop();
    return pos;
}