#ifndef PIECE_CONCRETE_HPP
#define PIECE_CONCRETE_HPP

#include "Piece.hpp"

class PieceOperateur;

/**
 * @class PieceConcrete
 * @brief Représente une pièce de jeu avec des positions définies.
 * Implémente les méthodes de la classe abstraite Piece.
 */
class PieceConcrete : public Piece {
    private:
        std::vector<Position> positions; ///< Les positions composant la pièce
        friend class PieceOperateur; ///< Pour permettre à l'opérateur de transformation d'accéder aux positions sans exposer publiquement les positions
        std::stack<Position> history;
    public:
        /**
         * @brief Constructeur de la classe PieceConcrete
         * @param positions Le vecteur de positions de la pièce
         * @return Une instance de la classe PieceConcrete
         */
        PieceConcrete(const std::vector<Position> &positions);

        /**
         * @brief Renvoie les positions de la pièce
         * @return Le vecteur de positions composant la pièce (référence constante)
         */
        const std::vector<Position>& getPositions() const;

        /**
         * @brief Déclenche une action sur la pièce en fonction de la position spécifiée.
         * 
         * @param position Position à partir de laquelle l'action est lancée
         * @param origin Pièce à l'origine de l'action
         */
        void trigger(const Position &position, Piece &origin, bool reverse = false);

        /**
         * @brief Accepte un opérateur de transformation.
         * Permet à un opérateur de transformation (p. ex.
         * un déplacement ou une rotation) d’interagir avec la pièce pour lui appliquer
         * des transformations.
         * 
         * @param v L'opérateur de transformation à accepter
         */
        void accept(const PieceOperateur &v, bool reverse = false);

        PieceOperateur* getOperateur(const Position& position) const override;

        void addHistory(const Position &position) override;
        Position getLatestPosition() override;

        virtual void affiche() const override{ 
            std::cout << "PieceConcrete : ";
            for (const Position &pos : positions) {
                std::cout << pos << " ";
            }
            std::cout << std::endl;
        };
};

#endif // PIECE_CONCRETE_HPP