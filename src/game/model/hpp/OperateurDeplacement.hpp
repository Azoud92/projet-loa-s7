#ifndef OPERATEUR_DEPLACEMENT_HPP
#define OPERATEUR_DEPLACEMENT_HPP

#include "PieceOperateur.hpp"
#include "OperateurRotation.hpp"
#include "OperateurSymetrie.hpp"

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
    public:
        /**
         * @brief Constructeur de la classe OperateurDeplacement
         * @param source La pièce source sur laquelle l'opérateur est appliqué
         * @param position La position d'origine sur laquelle l'opérateur est appliqué
         * @param sens L'orientation du déplacement
         */
        OperateurDeplacement(Piece &source, const Position &position, OrientationDeplacement sens);
        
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
         * @brief Affiche les informations de l'opérateur de déplacement
         */
        void affiche() const override;

        /**
         * @brief Transforme une position en appliquant le déplacement défini par l'opérateur.
         * 
         * @param position Position à transformer
         * @param reverse Indique si la transformation doit être inversée
         */
        void mapPosition(Position &p, bool reverse = false) const override;

        /**
         * @brief Visite une pièce concrète pour appliquer la transformation de déplacement.
         * 
         * Permet à l'opérateur de déplacement de visiter un autre opérateur de déplacement
         * pour appliquer une transformation sur les positions de l'opérateur visité.
         * 
         * @param x La pièce à visiter et à transformer
         * @param reverse Indique si la transformation doit être inversée
         */
        void visit(OperateurDeplacement &x, bool reverse = false) const override;

        /**
         * @brief Visite un opérateur de rotation pour appliquer une transformation.
         * 
         * Permet à l'opérateur de rotation de visiter un autre opérateur de rotation
         * pour appliquer une transformation sur les positions de l'opérateur visité.
         * 
         * @param x L'opérateur à visiter et à transformer
         * @param reverse Indique si la transformation doit être inversée
         */
        void visit(OperateurRotation &x, bool reverse = false) const override;

        /**
         * @brief Visite un opérateur de symétrie pour appliquer une transformation.
         * 
         * Permet à l'opérateur de symétrie de visiter un autre opérateur de symétrie
         * pour appliquer une transformation sur les positions de l'opérateur visité.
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
         * @brief Renvoie l'orientation du déplacement
         * @return L'orientation du déplacement
         */
        OrientationDeplacement getSens() const;

        /**
         * @brief Opérateur de pré-incrémentation
         * @return Une référence sur l'opérateur de déplacement
         */
        OperateurDeplacement& operator++();

        /**
         * @brief Opérateur de pré-décrémentation
         * @return Une référence sur l'opérateur de déplacement
         */
        OperateurDeplacement& operator--();

        /**
         * @brief Opérateur d'addition
         * @param n Le nombre d'itérations
         */
        OperateurDeplacement& operator+=(int n);

        /**
         * @brief Opérateur de soustraction
         * @param n Le nombre d'itérations
         */
        OperateurDeplacement& operator-=(int n);        

        /**
         * @brief Transforme une chaîne de caractères en orientation de déplacement
         * @param orientation La chaîne de caractères à transformer
         * @return L'orientation de déplacement correspondante
         */
        static OrientationDeplacement stringToOrientationDeplacement(const std::string &orientation);

    private:
        OrientationDeplacement sens; ///< L'orientation du déplacement
};

#endif // OPERATEUR_DEPLACEMENT_HPP