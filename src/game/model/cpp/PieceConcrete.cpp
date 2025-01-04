#include "../hpp/PieceConcrete.hpp"
#include "../hpp/PieceOperateur.hpp"

PieceConcrete::PieceConcrete(const std::vector<Position>& positions)
    : positions{positions} {
        if (positions.empty()) {
            throw std::invalid_argument("La pièce doit contenir au moins une position");
        }
    }

void PieceConcrete::trigger(const Position &position, Piece &origin, bool reverse) {}

const std::vector<Position>& PieceConcrete::getPositions() const {
    return positions;
}

Position PieceConcrete::getLatestPosition() {
    if (history.empty()) {
        throw std::runtime_error("Pas de position précédente");
    }
    Position pos = history.top();
    history.pop();
    return pos;
}

PieceOperateur* PieceConcrete::getOperateur(const Position& position) const {
    return nullptr;
}

void PieceConcrete::accept(const PieceOperateur &v, bool reverse) {
    v.visit(*this, reverse);
}

void PieceConcrete::addHistory(const Position &position) {
    history.push(position);
}

void PieceConcrete::affiche() const {
    std::cout << "PieceConcrete : ";
    for (const Position &pos : positions) {
        std::cout << pos << " ";
    }
    std::cout << std::endl;
}