#ifndef PLATEAU_HPP
#define PLATEAU_HPP

#include "../../../utils/hpp/Observable.hpp"
#include <set>
#include <map>
#include "Position.hpp"
#include "PieceOperateur.hpp"

class Piece;

/**
 * @class Plateau
 * @brief Représente le modèle du jeu : un plateau contenant des pièces, des zones d'arrivée et des cases valides
 * Hérite d'Observable pour notifier les observateurs lors de changements.
 */
class Plateau final : public Observable {
    public:
        /**
         * @brief Constructeur de Plateau
         * @param validPositions Les positions valides sur le plateau
         * @param arrivalZones Les zones d'arrivée pour chaque pièce
         * @param pieces Les pièces placées sur le plateau
         * @param nbMovesMax Le nombre maximum de mouvements autorisés
         * @param levelNumber Le numéro du niveau
         * @throws std::invalid_argument si une position n'est pas valide
         */
        Plateau(const std::set<Position>& validPositions,
                const std::map<Piece*, std::set<Position>>& arrivalZones,
                const std::vector<Piece*>& pieces,
                int nbMovesMax,
                int levelNumber);

        /**
         * @brief Destructeur de Plateau
         */
        virtual ~Plateau();

        /**
         * @brief Teste si le niveau est terminé (i.e. toutes les pièces sont dans leur zone d'arrivée respective)
         * @return true si le niveau est terminé, false sinon
         */
        bool isLevelCompleted() const;

        /**
         * @brief Teste si le nombre maximum de mouvements autorisés a été atteint
         * @return true si le nombre maximum de mouvements a été atteint, false sinon
         */
        bool isMaxMovesReached() const;

        /**
         * @brief Vérifie si une position est occupée par une pièce, en excluant une pièce donnée
         * @param pos La position à tester
         * @param currentPiece La pièce à exclure
         */
        bool isPositionOccupiedByPiece(const Position& pos, const Piece* currentPiece) const;

        /**
         * @brief Renvoie le nombre de mouvements effectués sur le plateau (i.e. le nombre de fois où une pièce a été déplacée / tournée...)
         * @return Le nombre de mouvements effectués
         */
        int getNbMoves() const;

        /** 
         * @brief Renvoie le nombre maximum de mouvements autorisés
         * @return Le nombre maximum de mouvements autorisés
         */
        int getNbMovesMax() const;

        /**
         * @brief Renvoie le numéro du niveau
         * @return Le numéro du niveau
         */
        int getLevelNumber() const;

        /**
         * @brief Charge un plateau depuis un fichier JSON
         * @param levelFile Le fichier JSON contenant les informations du niveau
         * @param levelNumber Le numéro du niveau
         * @return Le plateau chargé depuis le fichier
         */
        static Plateau loadFromJSON(const std::string& levelFile, int levelNumber);

    protected:
        /**
         * @brief Renvoie la liste des positions valides du plateau
         * @return La liste des positions valides du plateau
         */
        const std::set<Position>& getValidPositions() const;

        /**
         * @brief Renvoie la liste des pièces présentes sur le plateau
         * @return La liste des pièces présentes sur le plateau
         */
        const std::vector<Piece*>& getPieces() const;

        /**
         * @brief Renvoie la liste des zones d'arrivée pour chaque pièce
         * @return La liste des zones d'arrivée pour chaque pièce
         */
        const std::map<Piece*, std::set<Position>>& getArrivalZones() const;

        /**
         * @brief Incrémente le nombre de mouvements effectués sur le plateau
         */
        void incrementNbMoves();

        /**
         * @brief Annule le dernier mouvement effectué
         */
        void undo();

        /**
         * @brief Ajoute une pièce à l'historique des mouvements
         * @param piece La pièce à ajouter
         */
        void addHistory(Piece* piece);

        /**
         * @brief Vérifie si les pièces sont bien placées sur le plateau et corrige si nécessaire
         */
        void verify();

        friend class GameController;

    private:
        std::set<Position> validPositions; ///< Positions valides sur le plateau
        std::map<Piece*, std::set<Position>> arrivalZones; ///< Zones d'arrivée pour chaque pièce
        std::vector<Piece*> pieces; ///< Pièces placées sur le plateau
        int nbMoves; ///< Nombre de mouvements effectués
        const int nbMovesMax; ///< Nombre maximum de mouvements autorisés
        const int levelNumber; ///< Numéro du niveau
        std::stack<Piece*> history; ///< Historique des mouvements effectués  

        /**
         * @brief Valide un ensemble de positions
         * @param positions Les positions à valider
         * @throws std::invalid_argument si une position n'est pas valide
         */
        void validatePositions(const std::vector<Position>& positions) const;

        /**
         * @brief Renvoie l'opérateur présent à une position donnée, s'il existe
         * @param position La position à tester
         * @return L'opérateur présent à la position, ou nullptr si aucun opérateur n'est présent
         */
        PieceOperateur* getOperateurAtPosition(const Position& position) const;

        /**
         * @brief Teste si une position donnée est valide (i.e. fait partie des positions valides du plateau)
         * @param position La position à tester
         * @return true si la position est valide, false sinon
         */
        bool isPositionValid(const Position& position) const;

        /**
         * @brief Teste si une position donnée est vide (i.e. aucune pièce n'est placée dessus)
         * @param position La position à tester
         * @return true si la position est vide, false sinon
         */
        bool isPositionEmpty(const Position& position) const;

        /**
         * @brief Teste si une position donnée est dans une zone d'arrivée
         * @param position La position à tester
         * @return true si la position est dans une zone d'arrivée, false sinon
         */
        bool isInArrivalZone(const Position& position) const;
};

#endif // PLATEAU_HPP