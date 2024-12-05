#ifndef OPERATEUR_DEPLACEMENT_HPP
#define OPERATEUR_DEPLACEMENT_HPP

#include "PieceOperateur.hpp"
#include "OperateurRotation.hpp"
#include "OperateurSymetrie.hpp"
#include "Plateau.hpp"

/**
 * @enum OrientationDeplacement
 * @brief Enumération des orientations de déplacement possibles pour une pièce
 */
enum OrientationDeplacement { NORD, SUD, EST, OUEST };

/**
 * @class OperateurDeplacement
 * @brief Opérateur de déplacement pour une pièce de jeu
 */
class OperateurDeplacement : public PieceOperateur {
    private:
        OrientationDeplacement sens; ///< L'orientation du déplacement
        
    public:
        /**
         * @brief Constructeur de la classe OperateurDeplacement
         * @param source La pièce source sur laquelle l'opérateur est appliqué
         * @param position La position d'origine sur laquelle l'opérateur est appliqué
         * @param sens L'orientation du déplacement
         * @return Une instance de la classe OperateurDeplacement
         */
        OperateurDeplacement(Piece &source, const Position &position, OrientationDeplacement sens);
        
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
         * @brief Visite une pièce concrète pour appliquer la transformation de déplacement.
         * 
         * @param x La pièce à visiter et à transformer
         */
        virtual void visit(OperateurDeplacement &x, bool reverse = false) const;
        virtual void visit(OperateurRotation &x, bool reverse = false) const;
        virtual void visit(OperateurSymetrie &x, bool reverse = false) const;

        /**
         * @brief Transforme une position en appliquant le déplacement dans le sens courant (selon l'enum).
         */
        virtual void mapPosition(Position &p, bool reverse = false) const;

        /**
         * @brief Renvoie l'orientation du déplacement
         * @return L'orientation du déplacement
         */
        OrientationDeplacement getSens() const;

        // Opérateurs de préfixe
        OperateurDeplacement& operator++();
        OperateurDeplacement& operator--();
        OperateurDeplacement& operator+=(int n);
        OperateurDeplacement& operator-=(int n);

        void addHistory(const Position &position) override;
        Position getLatestPosition() override;

        static OrientationDeplacement stringToOrientationDeplacement(const std::string &orientation);

        virtual void affiche() const override{ 
            std::cout << "OperateurDeplacement : " << position << " sens = " << sens << std::endl;
            source.affiche();
        };
};

#endif // OPERATEUR_DEPLACEMENT_HPP