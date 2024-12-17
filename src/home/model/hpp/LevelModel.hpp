#ifndef LEVEL_MODEL_HPP
#define LEVEL_MODEL_HPP

#include "../../../utils/hpp/Observable.hpp"
#include <vector>
#include <string>

/**
 * @class LevelModel
 * @brief Classe représentant le modèle de la sélection de niveaux et de la progression dans le jeu (pattern MVC).
 * Hérite de la classe Observable pour notifier la vue des changements.
 */
class LevelModel final : public Observable {
    public:
        /**
         * @brief Constructeur du LevelModel
         * @param levels Liste des niveaux du jeu
         * @param unlockedLevels Liste des niveaux débloqués par le joueur
         * @param levelsPerPage Nombre de niveaux affichés par page
         * @throw std::invalid_argument Si les tailles de levels et unlockedLevels sont différentes ou si levelsPerPage est inférieur ou égal à 0
         */
        LevelModel(const std::vector<std::string>& levels, const std::vector<bool>& unlockedLevels, int levelsPerPage);
        
        /**
         * @brief Récupère la progression des niveaux pour la page courante
         * @return Vecteur de booléens représentant la progression des niveaux pour la page courante (true = débloqué, false = non débloqué)
         */
        const std::vector<bool> getProgressionForPage() const;

        /**
         * @brief Renvoie les noms de niveaux de façon lisible (i.e. "Niveau 1") pour la page courante
         */
        const std::vector<std::string> getReadableLevelsForPage() const;

        /**
         * @brief Définit la progression des niveaux
         * @param unlockedLevels Vecteur de booléens représentant la progression des niveaux (true = débloqué, false = non débloqué)
         * @throw std::invalid_argument Si la taille de unlockedLevels est différente de la progression originale
         */
        void setProgression(const std::vector<bool>& unlockedLevels);

        /**
         * @brief Renvoie le nombre total de pages de niveaux
         * @return Nombre total de pages
         */
        int getTotalPages() const;

        /**
         * @brief Renvoie la page courante de niveaux
         * @return Page courante
         */
        int getCurrentPage() const;

        /**
         * @brief Renvoie le nombre de niveaux par page
         * @return Nombre de niveaux par page
         */
        int getNbLevelsPerPage() const;

        /**
         * @brief Renvoie les noms de fichiers des niveaux pour la page actuelle
         * @return Vecteur de noms de fichiers de niveaux (i.e. "level1.json") pour la page actuelle
         */
        const std::vector<std::string> getLevelsForPage() const;

        /**
         * @brief Passe à la page précédente de niveaux
         */
        void previousPage();

        /**
         * @brief Passe à la page suivante de niveaux
         */
        void nextPage();

    private:
        const std::vector<std::string>& levels; ///< Liste des niveaux du jeu
        std::vector<bool> unlockedLevels; ///< Liste des niveaux débloqués par le joueur
        int levelsPerPage; ///< Nombre de niveaux affichés par page
        int currentPage; ///< Page courante

        /**
         * @brief Renvoie les index de début et de fin des niveaux pour la page actuelle
         * @return Paire d'entiers représentant les index de début et de fin des niveaux pour la page actuelle
         */
        std::pair<int, int> getPageIndexes() const;
};

#endif // LEVEL_MODEL_HPP