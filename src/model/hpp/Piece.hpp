#ifndef PIECE_HPP
#define PIECE_HPP

#include <vector>
#include "Position.hpp"

class PieceOperateur;

/**
 * @class Piece
 * @brief Classe abstraite représentant une pièce de jeu incluant des méthodes pour
 * obtenir leurs positions, déclencher des actions et accepter des opérateurs de transformation
 * pour les différents déplacements possibles.
 */
class Piece {
    public:
        /**
         * @brief Déclenche une action sur la pièce en fonction de la position spécifiée.
         * 
         * @param position Position à partir de laquelle l'action est lancée
         * @param origin Pièce à l'origine de l'action
         */
        virtual void trigger(const Position &position, Piece &origin) = 0;

        /**
         * @brief Déclenche une action sur la pièce
         * Appelle la méthode trigger en utilisant la pièce actuelle
         * comme origine.
         * 
         * @param position Position de la pièce
         */
        void trigger(const Position &position);

        /**
         * @brief Renvoie les positions de la pièce
         * @return Le vecteur de positions composant la pièce (référence constante)
         */
        virtual const std::vector<Position>& getPositions() const = 0;

        /**
         * @brief Accepte un opérateur de transformation.
         * Permet à un opérateur de transformation (p. ex.
         * un déplacement ou une rotation) d’interagir avec la pièce pour lui appliquer
         * des transformations.
         * 
         * @param v L'opérateur de transformation à accepter
         */
        virtual void accept(const PieceOperateur &v) = 0;

        virtual PieceOperateur* getOperateur(const Position& position) const = 0;
};

#endif // PIECE_HPP