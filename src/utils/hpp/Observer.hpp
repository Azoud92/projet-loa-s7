#ifndef OBSERVER_HPP
#define OBSERVER_HPP

/**
 * @class Observer
 * @brief Interface fonctionnelle représentant un observateur (pattern observer)
 */
class Observer {
    public:
        /**
         * @brief Met à jour l'observateur lors d'un changement d'état de l'objet observé
         */
        virtual void update() = 0;
};

#endif // OBSERVER_HPP