#ifndef PIECE_OPERATEUR_HPP
#define PIECE_OPERATEUR_HPP

#include "PieceConcrete.hpp"
#include "Plateau.hpp"

class Plateau;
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

        /**
         * @brief Vérifie si une position n'appartient pas à la pièce source
         * @param position La position à vérifier
         * @return true si la position n'appartient pas à la pièce source, false sinon
         */
        bool isNotInPiece(const Position &position) const;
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
        const std::vector<Position>& getPositions() const;

        /**
         * @brief Déclenche une action sur la pièce en fonction de la position relative spécifiée.
         * Cette méthode vérifie si la position fournie correspond à la position de référence
         * de l'opérateur. Si c'est le cas, elle déclenche une action sur la pièce d'origine.
         * 
         * @param relativePos Position relative à la position d'origine pour savoir si l'action doit être déclenchée
         * @param origin Pièce à l'origine de l'action
         */
        void trigger(const Position &relativePos, Piece &origin, bool reverse = false) override;

        /**
         * @brief Transforme une position en appliquant le déplacement défini par l'opérateur.
         * 
         * @param position Position à transformer
         */
        virtual void mapPosition(Position &position, bool reverse = false) const = 0;

        /**
         * @brief Visite une pièce concrète pour appliquer une transformation.
         * 
         * Permet à l'opérateur d'appliquer une transformation sur une instance de PieceConcrete.
         * Utilise mapPosition pour ajuster chaque position de PieceConcrete.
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
         * @param v L'opérateur de déplacement à visiter et à transformer
         */
        virtual void visit(OperateurDeplacement &v, bool reverse = false) const = 0;
        virtual void visit(OperateurRotation &v, bool reverse = false) const = 0;
        virtual void visit(OperateurSymetrie &v, bool reverse = false) const = 0;

        /**
         * @brief Accepte un opérateur de pièce pour une interaction.
         * 
         * Permet à un autre opérateur de pièce de visiter cet opérateur et d'appliquer
         * des transformations ou des interactions selon le type de l'opérateur.
         * 
         * @param v Référence à l'opérateur de pièce à accepter.
         */
        virtual void accept(const PieceOperateur &v, bool reverse = false) = 0;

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

        /**
         * @brief Vérifie si l'opération est valide
         * @param plateau Référence au plateau de jeu
         * @return true si l'opération est valide, false sinon
         */
        virtual bool operationIsValid(const Plateau& plateau) const = 0;

        void addHistory(const Position &position) override;
        Position getLatestPosition() override; 
};

#endif // PIECE_OPERATEUR_HPP