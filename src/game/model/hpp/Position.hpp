#ifndef POSITION_HPP
#define POSITION_HPP

#include <iostream>

/**
 * @class Position
 * @brief Représente une position de coordonnées (x, y)
 */
class Position final {
    private:
        int x; ///< Coordonnée x
        int y; ///< Coordonnée y
    public:
        /**
         * @brief Constructeur de Position
         * @param x Coordonnée x
         * @param y Coordonnée y
         * @return Une nouvelle instance de Position
         * @throws std::invalid_argument si x ou y sont négatifs
         */
        Position(int x, int y);

        /**
         * @brief Teste si deux positions sont égales
         * @param Position La position à comparer
         * @return true si les positions sont égales, false sinon
         */
        bool operator==(const Position &) const;

        /**
         * @brief Teste si une position est inférieure à une autre
         * @param Position La position à comparer
         * @return true si la position est inférieure, false sinon
         */
        bool operator<(const Position &) const;

        /**
         * @brief Renvoie la coordonnée x
         * @return La coordonnée x
         */
        int getX() const;

        /**
         * @brief Renvoie la coordonnée y
         * @return La coordonnée y
         */
        int getY() const;

        /**
         * @brief Modifie la coordonnée x
         * @param x La nouvelle coordonnée x
         * @throws std::invalid_argument si x est négatif
         */
        void setX(int x);

        /**
         * @brief Modifie la coordonnée y
         * @param y La nouvelle coordonnée y
         * @throws std::invalid_argument si y est négatif
         */
        void setY(int y);
};

/**
 * @brief Opérateur d'affichage
 * @param out Le flux de sortie
 * @param position La position à afficher
 * @return Le flux de sortie
 */
std::ostream &operator<<(std::ostream &out, const Position &position);

#endif // POSITION_HPP