#ifndef OPERATEUR_DEPLACEMENT_HPP
#define OPERATEUR_DEPLACEMENT_HPP

#include "PieceOperateur.hpp"

enum OrientationDeplacement { NORD, SUD, EST, OUEST };
class OperateurDeplacement : public PieceOperateur {
    public:
        OrientationDeplacement sens;
        OperateurDeplacement(Piece &source, const Position &position, OrientationDeplacement sens);
        virtual void accept(const PieceOperateur &v);
        virtual void visit(OperateurDeplacement &x) const;
        // virtual void visit(OperateurRotation &x) const;
        // virtual void visit(OperateurSymetrie &x) const;

        virtual void mapPosition(Position &p) const;
};

#endif // OPERATEUR_DEPLACEMENT_HPP