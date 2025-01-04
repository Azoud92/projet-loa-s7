#ifndef OPERATEUR_ROTATION_HPP
#define OPERATEUR_ROTATION_HPP

#include "PieceOperateur.hpp"
#include "OperateurDeplacement.hpp"
#include "OperateurSymetrie.hpp"

/**
 * @enum OrientationRotation
 * @brief Enumération des orientations de rotation possibles pour une pièce
 */
enum OrientationRotation { HORAIRE, ANTI_HORAIRE };

/**
 * @class OperateurRotation
 * @brief Opérateur de rotation pour une pièce de jeu
 */
class OperateurRotation : public PieceOperateur {
    public:
        /**
         * @brief Constructeur de la classe OperateurRotation
         * @param source La pièce source sur laquelle l'opérateur est appliqué
         * @param position La position d'origine sur laquelle l'opérateur est appliqué
         * @param sens L'orientation de la rotation
         */
        OperateurRotation(Piece &source, const Position &position, OrientationRotation sens);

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
        void accept(const PieceOperateur &v, bool reverse = false) override;

        /**
         * @brief Ajoute une position à l'historique de l'opérateur
         * @param position La position à ajouter
         */
        void addHistory(const Position &position) override;

        /**
         * @brief Affiche les informations de l'opérateur de rotation
         */
        void affiche() const override;

        /**
         * @brief Transforme une position en appliquant la rotation définie par l'opérateur.
         * 
         * @param position Position à transformer
         * @param reverse Indique si la transformation doit être inversée
         */
        void mapPosition(Position &p, bool reverse = false) const override;

        /**
         * @brief Visite une pièce concrète pour appliquer la transformation de rotation.
         * 
         * Permet à l'opérateur de rotation de visiter un autre opérateur de rotation
         * pour appliquer une transformation sur les positions de l'opérateur visité.
         * 
         * @param x La pièce à visiter et à transformer
         * @param reverse Indique si la transformation doit être inversée
         */
        void visit(OperateurRotation &x, bool reverse = false) const override;

        /**
         * @brief Visite un opérateur de déplacement pour appliquer une transformation.
         * 
         * @param x L'opérateur à visiter et à transformer
         * @param reverse Indique si la transformation doit être inversée
         */
        void visit(OperateurDeplacement &x, bool reverse = false) const override;

        /**
         * @brief Visite un opérateur de symétrie pour appliquer une transformation.
         * 
         * @param x L'opérateur à visiter et à transformer
         * @param reverse Indique si la transformation doit être inversée
         */
        void visit(OperateurSymetrie &x, bool reverse = false) const override;

        /**
         * @brief Renvoie le type de l'opérateur
         * @return Le type de l'opérateur
         */
        std::string getType() const override;

        /**
         * @brief Renvoie la direction de l'opérateur
         * @return La direction de l'opérateur
         */
        int getDirection() const override;

        /**
         * @brief Renvoie l'orientation de la rotation
         * @return L'orientation de la rotation
         */
        OrientationRotation getSens() const;

        /**
         * @brief Opérateur de pré-incrémentation
         * @return Une référence sur l'opérateur de rotation
         */
        OperateurRotation& operator++();

        /**
         * @brief Transforme une chaîne de caractères en orientation de rotation
         * @param orientation La chaîne de caractères à transformer
         * @return L'orientation de rotation correspondante
         */
        static OrientationRotation stringToOrientationRotation(const std::string &orientation);

    private:
        OrientationRotation sens; ///< L'orientation de la rotation
};

#endif // OPERATEUR_ROTATION_HPP