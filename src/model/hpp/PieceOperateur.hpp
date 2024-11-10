#ifndef PIECE_OPERATEUR_HPP
#define PIECE_OPERATEUR_HPP

#include "PieceConcrete.hpp"

class OperateurDeplacement;
class PieceOperateur : public Piece {
    public:
        Piece &source;
        Position position;
        PieceOperateur(Piece &source, const Position &position);
        const std::vector<Position>& getPositions() const;
        void trigger(const Position &relativePos, Piece &origin);
        virtual void mapPosition(Position &) const = 0;
        virtual void visit(PieceConcrete &p) const;
        virtual void visit(OperateurDeplacement &) const = 0;
        // virtual void visit(OperateurRotation &) const = 0;
        // virtual void visit(OperateurSymetrie &) const = 0;
        virtual void accept(const PieceOperateur &v) = 0;
};

#endif // PIECE_OPERATEUR_HPP