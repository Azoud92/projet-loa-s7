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
    public:
        /**
         * @brief Constructeur de la classe PieceConcrete
         * @param positions Le vecteur de positions de la pièce
         * @throw std::invalid_argument si le vecteur de positions est vide
         */
        PieceConcrete(const std::vector<Position> &positions);        

        /**
         * @brief Déclenche une action sur la pièce en fonction de la position spécifiée.
         * 
         * @param position Position à partir de laquelle l'action est lancée
         * @param origin Pièce à l'origine de l'action
         * @param reverse Indique si l'action doit être annulée
         */
        void trigger(const Position &position, Piece &origin, bool reverse = false) override;

        /**
         * @brief Renvoie les positions de la pièce
         * @return Le vecteur de positions composant la pièce
         */
        const std::vector<Position>& getPositions() const override;

        /**
         * @brief Renvoie la dernière position de la pièce enregistrée dans l'historique, et la dépile de celui-ci.
         * @return La dernière position de la pièce
         */
        Position getLatestPosition() override;

        /**
         * @brief Renvoie un opérateur de transformation à partir de la position spécifiée.
         * @param position Position de l'opérateur
         * @return Un pointeur vers l'opérateur de transformation (ou nullptr si aucun opérateur n'est trouvé)
         */
        PieceOperateur* getOperateur(const Position& position) const override;

        /**
         * @brief Accepte un opérateur de transformation.
         * Permet à un opérateur de transformation (p. ex.
         * un déplacement ou une rotation) d’interagir avec la pièce pour lui appliquer
         * des transformations.
         * 
         * @param v L'opérateur de transformation à accepter
         * @param reverse Indique si l'opérateur doit être inversé
         */
        void accept(const PieceOperateur &v, bool reverse = false) override;

        /**
         * @brief Ajoute une position à l'historique de la pièce.
         * @param position Position à ajouter à l'historique
         */
        void addHistory(const Position &position) override;

        /**
         * @brief Affiche les positions de la pièce.
         */
        void affiche() const override;

    private:
        std::vector<Position> positions; ///< Les positions composant la pièce
        std::stack<Position> history; ///< Historique des positions de la pièce
        friend class PieceOperateur; ///< Pour permettre à l'opérateur de transformation d'accéder aux positions sans exposer publiquement ces dernières
};

#endif // PIECE_CONCRETE_HPP