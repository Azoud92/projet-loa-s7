#ifndef OBSERVABLE_HPP
#define OBSERVABLE_HPP

#include "Observer.hpp"
#include <vector>

/**
 * @class Observable
 * @brief Classe représentant un objet observable (pattern observer)
 */
class Observable {
    public:
        /**
         * @brief Ajoute un observateur à la liste des observateurs
         * @param observer Observateur à ajouter
         */
        void addObserver(Observer* observer);

        /**
         * @brief Supprime un observateur de la liste des observateurs
         * @param observer Observateur à supprimer
         */
        void removeObserver(Observer* observer);

        /**
         * @brief Notifie tous les observateurs
         * 
         * Appelle la méthode update() de tous les observateurs
         */
        void notifyAll();
    private:
        std::vector<Observer*> observers; ///< Liste des observateurs
};

#endif // OBSERVABLE_HPP