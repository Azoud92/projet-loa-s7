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
    public:
        /**
         * @brief Constructeur de la classe PieceOperateur
         * @param source La pièce source sur laquelle l'opérateur est appliqué
         * @param position La position d'origine sur laquelle l'opérateur est appliqué
         */
        PieceOperateur(Piece &source, const Position &position);

        virtual ~PieceOperateur() override;

        /**
         * @brief Déclenche une action sur la pièce en fonction de la position spécifiée.
         * 
         * @param position Position à partir de laquelle l'action est lancée
         * @param origin Pièce à l'origine de l'action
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
         * @brief Accepte un opérateur de transformation.
         * Permet à un opérateur de transformation (p. ex.
         * un déplacement ou une rotation) d’interagir avec la pièce pour lui appliquer
         * des transformations.
         * 
         * @param v L'opérateur de transformation à accepter
         * @param reverse Indique si l'opérateur doit être inversé
         */
        virtual void accept(const PieceOperateur &v, bool reverse = false) override = 0;

        /**
         * @brief Renvoie un opérateur de transformation à partir de la position spécifiée.
         * @param position Position de l'opérateur
         */
        PieceOperateur* getOperateur(const Position& position) const override;

        /**
         * @brief Ajoute une position à l'historique de l'opérateur.
         * @param position Position à ajouter à l'historique
         */
        void addHistory(const Position &position) override;        

        /**
         * @brief Affiche les informations de l'opérateur dans la console.
         */
        virtual void affiche() const override = 0;

        /**
         * @brief Transforme une position en appliquant le déplacement défini par l'opérateur.         * 
         * @param position Position à transformer
         * @param reverse Indique si la transformation doit être inversée
         */
        virtual void mapPosition(Position &position, bool reverse = false) const = 0;

        /**
         * @brief Visite une pièce concrète pour appliquer la transformation.
         * @param p La pièce à visiter et à transformer
         * @param reverse Indique si la transformation doit être inversée
         */
        virtual void visit(PieceConcrete &p, bool reverse = false) const;

        /**
         * @brief Visite un opérateur de déplacement pour appliquer une transformation.
         * 
         * Permet à l'opérateur de déplacement de visiter un autre opérateur de déplacement
         * pour appliquer une transformation sur les positions de l'opérateur visité.
         * 
         * @param v L'opérateur à visiter et à transformer
         * @param reverse Indique si la transformation doit être inversée
         */
        virtual void visit(OperateurDeplacement &v, bool reverse = false) const = 0;

        /**
         * @brief Visite un opérateur de rotation pour appliquer une transformation.
         * 
         * Permet à l'opérateur de rotation de visiter un autre opérateur de rotation
         * pour appliquer une transformation sur les positions de l'opérateur visité.
         * 
         * @param v L'opérateur à visiter et à transformer
         * @param reverse Indique si la transformation doit être inversée
         */
        virtual void visit(OperateurRotation &v, bool reverse = false) const = 0;

        /**
         * @brief Visite un opérateur de symétrie pour appliquer une transformation.
         * 
         * Permet à l'opérateur de symétrie de visiter un autre opérateur de symétrie
         * pour appliquer une transformation sur les positions de l'opérateur visité.
         * 
         * @param v L'opérateur à visiter et à transformer
         * @param reverse Indique si la transformation doit être inversée
         */
        virtual void visit(OperateurSymetrie &v, bool reverse = false) const = 0;
        
        /**
         * @brief Renvoie la position d'origine de l'opérateur
         * @return La position d'origine de l'opérateur
         */
        Position getOperatorPosition() const;

        /**
         * @brief Définit la position d'origine de l'opérateur
         * @param newPosition La nouvelle position d'origine de l'opérateur
         */
        void setOperatorPosition(const Position &newPosition);

        /**
         * @brief Renvoie le type de l'opérateur
         * @return Le type de l'opérateur
         */
        virtual std::string getType() const = 0;

        /**
         * @brief Renvoie la direction de l'opérateur
         * @return La direction de l'opérateur
         */
        virtual int getDirection() const = 0;

    private:
        Piece &source; ///< La pièce source sur laquelle l'opérateur est appliqué
        Position position; ///< La position d'origine sur laquelle l'opérateur est appliqué
        std::stack<Position> history; ///< Historique des positions de l'opérateur

        // Pour ne pas exposer publiquement les attributs
        friend class OperateurDeplacement;
        friend class OperateurRotation; 
        friend class OperateurSymetrie;
};

#endif // PIECE_OPERATEUR_HPP