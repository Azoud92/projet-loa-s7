#ifndef PIECE_HPP
#define PIECE_HPP

#include <vector>
#include "Position.hpp"

class PieceOperateur;
class Piece {
    public:
        virtual void trigger(const Position &position, Piece &origin) = 0;
        void trigger(const Position &position);
        virtual const std::vector<Position>& getPositions() const = 0;
        virtual void accept(const PieceOperateur &v) = 0;
};

#endif // PIECE_HPP