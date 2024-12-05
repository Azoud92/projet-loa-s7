#ifndef OPERATEUR_SYMETRIE_HPP
#define OPERATEUR_SYMETRIE_HPP

#include "PieceOperateur.hpp"
#include "OperateurDeplacement.hpp"
#include "OperateurRotation.hpp"
#include "Plateau.hpp"

/**
 * @enum OrientationSymetrie
 * @brief Enumération des orientations de symétrie possibles pour une pièce
 */
enum OrientationSymetrie { HORIZONTALE, VERTICALE };

/**
 * @class OperateurSymetrie
 * @brief Opérateur de symétrie pour une pièce de jeu
 */
class OperateurSymetrie : public PieceOperateur {
    private:
        OrientationSymetrie sens; ///< L'orientation de la symétrie
    
    public:
        /**
         * @brief Constructeur de la classe OperateurSymetrie
         * @param source La pièce source sur laquelle l'opérateur est appliqué
         * @param position La position d'origine sur laquelle l'opérateur est appliqué
         * @param sens L'orientation de la symétrie
         * @return Une instance de la classe OperateurSymetrie
         */
        OperateurSymetrie(Piece &source, const Position &position, OrientationSymetrie sens);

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
         * @brief Visite une pièce concrète pour appliquer la transformation de symétrie.
         * 
         * @param x La pièce à visiter et à transformer
         */
        virtual void visit(OperateurSymetrie &x, bool reverse = false) const;
        virtual void visit(OperateurDeplacement &x, bool reverse = false) const;
        virtual void visit(OperateurRotation &x, bool reverse = false) const;

        /**
         * @brief Transforme une position en appliquant la symétrie dans le sens courant (selon l'enum).
         * 
         * @param p Position à transformer
         */
        virtual void mapPosition(Position &p, bool reverse = false) const;

        /**
         * @brief Renvoie l'orientation de la symétrie
         * @return L'orientation de la symétrie
         */
        OrientationSymetrie getSens() const;

        OperateurSymetrie& operator++();

        void addHistory(const Position &position) override;
        Position getLatestPosition() override;

        static OrientationSymetrie stringToOrientationSymetrie(const std::string &orientation);

        virtual void affiche() const override{ 
            std::cout << "OperateurSymetrie : " << "Position : " << position << " Sens : " << sens << std::endl;
            source.affiche();
        };
};

#endif // OPERATEUR_SYMETRIE_HPP