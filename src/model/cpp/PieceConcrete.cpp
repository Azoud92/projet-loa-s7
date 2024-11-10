#include "../hpp/PieceConcrete.hpp"
#include "../hpp/PieceOperateur.hpp"

PieceConcrete::PieceConcrete(const std::vector<Position>& positions) : positions{positions} {}

const std::vector<Position>& PieceConcrete::getPositions() const {
    return positions;
}

void PieceConcrete::trigger(const Position &position, Piece &origin) {
    
}

void PieceConcrete::accept(const PieceOperateur &v) {
    v.visit(*this);
}