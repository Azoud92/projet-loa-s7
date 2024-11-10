#ifndef PIECE_CONCRETE_HPP
#define PIECE_CONCRETE_HPP

#include "Piece.hpp"

class PieceOperateur;
class PieceConcrete : public Piece {
    public:
        std::vector<Position> positions;
        PieceConcrete(const std::vector<Position> &positions);
        const std::vector<Position>& getPositions() const;
        void trigger(const Position &position, Piece &origin);
        void accept(const PieceOperateur &v);
};

#endif // PIECE_CONCRETE_HPP