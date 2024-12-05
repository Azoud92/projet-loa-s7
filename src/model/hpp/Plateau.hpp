#ifndef PLATEAU_HPP
#define PLATEAU_HPP

#include <set>
#include <map>
#include <stack>
#include "Position.hpp"
#include "PieceOperateur.hpp"
#include "OperateurDeplacement.hpp"
#include "OperateurRotation.hpp"
#include "OperateurSymetrie.hpp"

class Piece;

/**
 * @class Plateau
 * @brief Représente un plateau de jeu, qui est composé de cases valides, de pièces à des positions spécifiques et de zones d'arrivée pour chaque pièce
 */
class Plateau final {
    private:
        std::set<Position> validPositions; // Les positions valides du plateau (étant donné que celui-ci n'est pas régulier)
        std::map<Piece*, std::set<Position>> zonesArrivees; // Les positions d'arrivée pour chaque pièce
        std::vector<Piece*> pieces; // Les pièces placées sur le plateau
        int nbMouvements; // Le nombre de mouvements effectués
        const int nbMouvementsMax; // Le nombre de mouvements maximum autorisés
        std::stack<Piece*> history;
    public:
        /**
         * @brief Constructeur de Plateau
         * @param validPositions Les positions valides du plateau
         * @param zonesArrivees Les positions d'arrivée pour chaque pièce
         * @param pieces Les pièces placées sur le plateau
         * @param nbMouvementsMax Le nombre de mouvements maximum autorisés
         * @return Une nouvelle instance de Plateau
         * @throws std::invalid_argument si une position de pièce ou de zone d'arrivée n'est pas valide
         */
        Plateau(const std::set<Position>& validPositions,
                const std::map<Piece*, std::set<Position>>& zonesArrivees,
                const std::vector<Piece*>& pieces,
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

        /**
         * @brief Renvoie la liste des positions valides du plateau
         * @return La liste des positions valides du plateau
         */
        const std::set<Position>& getValidPositions() const;

        /**
         * @brief Renvoie la liste des pièces placées sur le plateau
         * @return La liste des pièces placées sur le plateau
         */
        const std::vector<Piece*>& getPieces() const;

        /**
         * @brief Renvoie la PieceOperateur sur la position si il y en a
         * @param position La position à tester
         * @return La PieceOperateur sur la position si il y en a, nullptr sinon
         */
        PieceOperateur* getOperateurAtPosition(const Position& position) const;

        bool isInArrivalZone(const Position& position) const;

        const std::map<Piece*, std::set<Position>>& getZonesArrivees() const;

        void incrementNbMouvements();

        bool maxMouvementsReached() const;

        void undo();

        void addHistory(Piece* piece);

        void verify();

        bool isPositionOccupiedByPiece(const Position& pos, const Piece* currentPiece) const;

        static Plateau chargerDepuisJson(const std::string& fichierNiveau);
};

#endif // PLATEAU_HPP