#ifndef OPERATEUR_ROTATION_HPP
#define OPERATEUR_ROTATION_HPP

#include "PieceOperateur.hpp"
#include "OperateurDeplacement.hpp"
#include "OperateurSymetrie.hpp"
#include "Plateau.hpp"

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
    private:
        OrientationRotation sens; ///< L'orientation de la rotation
    
    public:
        /**
         * @brief Constructeur de la classe OperateurRotation
         * @param source La pièce source sur laquelle l'opérateur est appliqué
         * @param position La position d'origine sur laquelle l'opérateur est appliqué
         * @param sens L'orientation de la rotation
         * @return Une instance de la classe OperateurRotation
         */
        OperateurRotation(Piece &source, const Position &position, OrientationRotation sens);

        /**
         * @brief Accepte un opérateur de transformation.
         * Permet à un opérateur de transformation (p. ex.
         * un déplacement ou une rotation) d’interagir avec la pièce pour lui appliquer
         * des transformations.
         * 
         * @param v L'opérateur de transformation à accepter
         */
        virtual void accept(const PieceOperateur &v, bool reverse = false);

        /**
         * @brief Visite une pièce concrète pour appliquer la transformation de rotation.
         * 
         * @param x La pièce à visiter et à transformer
         */
        virtual void visit(OperateurRotation &x, bool reverse = false) const;
        virtual void visit(OperateurDeplacement &x, bool reverse = false) const;
        virtual void visit(OperateurSymetrie &x, bool reverse = false) const;

        /**
         * @brief Transforme une position en appliquant la rotation dans le sens courant (selon l'enum).
         * 
         * @param p Position à transformer
         */
        virtual void mapPosition(Position &p, bool reverse = false) const;

        /**
         * @brief Renvoie l'orientation de la rotation
         * @return L'orientation de la rotation
         */
        OrientationRotation getSens() const;

        OperateurRotation& operator++();

        void addHistory(const Position &position) override;
        Position getLatestPosition() override;

        static OrientationRotation stringToOrientationRotation(const std::string &orientation);

        virtual void affiche() const override {
            std::cout << "OperateurRotation : " << position << " sens = " << sens << std::endl;
            source.affiche();
        }
};

#endif // OPERATEUR_ROTATION_HPP