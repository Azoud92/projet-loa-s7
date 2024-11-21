#include "../hpp/PieceConcrete.hpp"
#include "../hpp/PieceOperateur.hpp"

PieceConcrete::PieceConcrete(const std::vector<Position>& positions) : positions{positions} {}

const std::vector<Position>& PieceConcrete::getPositions() const {
    return positions;
}

void PieceConcrete::trigger(const Position &position, Piece &origin) {
    for (auto &pos : positions) {
        if (pos == position) {
            if (auto* operateur = dynamic_cast<PieceOperateur*>(&origin)) {
                operateur->visit(*this);
            }
            break;
        }
    }
}

void PieceConcrete::accept(const PieceOperateur &v) {
    v.visit(*this);
}

PieceOperateur* PieceConcrete::getOperateur(const Position& position) const {
    return nullptr;
}
