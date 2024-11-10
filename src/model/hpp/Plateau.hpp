#ifndef PLATEAU_HPP
#define PLATEAU_HPP

#include <set>
#include <map>
#include "Position.hpp"
#include "Piece.hpp"

/**
 * @class Plateau
 * @brief Représente un plateau de jeu, qui est composé de cases valides, de pièces à des positions spécifiques et de zones d'arrivée pour chaque pièce
 */
class Plateau final {
    private:
        std::set<Position> validPositions; // Les positions valides du plateau (étant donné que celui-ci n'est pas régulier)
        std::map<Position, Piece*> piecesPositions; // Les pièces placées sur le plateau
        std::map<Piece*, std::set<Position>> zonesArrivees; // Les positions d'arrivée pour chaque pièce
        int nbMouvements; // Le nombre de mouvements effectués
        const int nbMouvementsMax; // Le nombre de mouvements maximum autorisés
    public:
        /**
         * @brief Constructeur de Plateau
         * @param validPositions Les positions valides du plateau
         * @param piecesPositions Les pièces placées sur le plateau
         * @param zonesArrivees Les positions d'arrivée pour chaque pièce
         * @param nbMouvementsMax Le nombre de mouvements maximum autorisés
         * @return Une nouvelle instance de Plateau
         * @throws std::invalid_argument si une position de pièce ou de zone d'arrivée n'est pas valide
         */
        Plateau(const std::set<Position>& validPositions,
                const std::map<Position, Piece*>& piecesPositions,
                const std::map<Piece*, std::set<Position>>& zonesArrivees,
                int nbMouvementsMax);

        /**
         * @brief Teste si une position donnée est valide
         * @param position La position à tester
         * @return true si la position est valide, false sinon
         */
        bool isPositionValid(const Position& position) const;

        /**
         * @brief Teste si une position donnée ne contient pas de pièce
         * @param position La position à tester
         * @return true si la position est vide, false sinon
         */
        bool isPositionEmpty(const Position& position) const;

        /**
         * @brief Teste si le niveau est terminé (i.e. toutes les pièces sont dans leur zone d'arrivée)
         * @return true si le niveau est terminé, false sinon
         */
        bool isLevelCompleted() const;

        /**
         * @brief Renvoie le nombre de mouvements effectués
         * @return Le nombre de mouvements effectués
         */
        int getNbMouvements() const;

        /**
         * @brief Renvoie le nombre de mouvements maximum autorisés
         * @return Le nombre de mouvements maximum autorisés
         */
        int getNbMouvementsMax() const;
};

#endif // PLATEAU_HPP