#ifndef PIECE_OPERATEUR_HPP
#define PIECE_OPERATEUR_HPP

#include "Piece.hpp"
#include "Position.hpp"
#include "PieceConcrete.hpp"
#include <stack>

class OperateurDeplacement;
class OperateurRotation;
class OperateurSymetrie;

/**
 * @class PieceOperateur
 * @brief Classe abstraite représentant un opérateur de transformation
 * pour les différentes actions possibles sur une pièce de jeu.
 */
class PieceOperateur : public Piece {
    protected:
        Piece &source; ///< La pièce source sur laquelle l'opérateur est appliqué
        Position position; ///< La position d'origine sur laquelle l'opérateur est appliqué
        std::stack<Position> history;

        friend class OperateurDeplacement; ///< Pour permettre à l'opérateur de déplacement d'accéder à la position sans exposer publiquement la position
        friend class OperateurRotation; ///< Pour permettre à l'opérateur de rotation d'accéder à la position sans exposer publiquement la position
        friend class OperateurSymetrie; ///< Pour permettre à l'opérateur de symétrie d'accéder à la position sans exposer publiquement la position

    public:
        /**
         * @brief Constructeur de la classe PieceOperateur
         * @param source La pièce source sur laquelle l'opérateur est appliqué
         * @param position La position d'origine sur laquelle l'opérateur est appliqué
         * @return Une instance de la classe PieceOperateur
         */
        PieceOperateur(Piece &source, const Position &position);

        /**
         * @brief Renvoie les positions de la pièce
         * @return Le vecteur de positions composant la pièce (référence constante)
         */
        virtual const std::vector<Position>& getPositions() const override;

        /**
         * @brief Déclenche une action sur la pièce en fonction de la position spécifiée.
         * 
         * @param position Position à partir de laquelle l'action est lancée
         * @param origin Pièce à l'origine de l'action
         */
        virtual void trigger(const Position &position, Piece &origin, bool reverse = false) override;

        /**
         * @brief Transforme une position en appliquant le déplacement défini par l'opérateur.
         * 
         * @param position Position à transformer
         */
        virtual void mapPosition(Position &position, bool reverse = false) const = 0;

        /**
         * @brief Accepte un opérateur de transformation.
         * Permet à un opérateur de transformation (p. ex.
         * un déplacement ou une rotation) d’interagir avec la pièce pour lui appliquer
         * des transformations.
         * 
         * @param v L'opérateur de transformation à accepter
         */
        virtual void accept(const PieceOperateur &v, bool reverse = false) = 0;

        /**
         * @brief Visite une pièce concrète pour appliquer la transformation.
         * 
         * @param p La pièce à visiter et à transformer
         */
        virtual void visit(PieceConcrete &p, bool reverse = false) const;

        /**
         * @brief Visite un opérateur de déplacement pour appliquer une transformation.
         * 
         * Permet à l'opérateur de déplacement de visiter un autre opérateur de déplacement
         * pour appliquer une transformation sur les positions de l'opérateur visité.
         * 
         * @param v L'opérateur à visiter et à transformer
         */
        virtual void visit(OperateurDeplacement &v, bool reverse = false) const = 0;
        virtual void visit(OperateurRotation &v, bool reverse = false) const = 0;
        virtual void visit(OperateurSymetrie &v, bool reverse = false) const = 0;
        
        /**
         * @brief Renvoie la position d'origine de l'opérateur
         * @return La position d'origine de l'opérateur
         */
        Position getPosition() const;

        /**
         * @brief Définit la position d'origine de l'opérateur
         * @param newPosition La nouvelle position d'origine de l'opérateur
         */
        void setPosition(const Position &newPosition);

        PieceOperateur* getOperateur(const Position& position) const override;

        void addHistory(const Position &position) override;
        Position getLatestPosition() override; 

        virtual void affiche() const override = 0;
};

#endif // PIECE_OPERATEUR_HPP