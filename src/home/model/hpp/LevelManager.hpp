#ifndef LEVEL_MANAGER_HPP
#define LEVEL_MANAGER_HPP

#include <vector>
#include <string>

/**
 * @class LevelManager
 * @brief Gère les niveaux et la progression dans le jeu (au niveau système avec des créations / chargement de fichiers, etc.)
 */
class LevelManager final {
    public:
        /**
         * @brief Constructeur du LevelManager
         * @param levelsPath Chemin vers le dossier contenant les niveaux au format json
         * @param progressionPath Chemin vers le fichier de progression au format json
         */
        LevelManager(const std::string& levelsPath, const std::string& progressionPath);

        /**
         * @brief Renvoie la liste des niveaux présents
         * @return La liste des niveaux sous une liste de strings (chemins vers les fichiers)
         */
        const std::vector<std::string>& getLevels();

        /**
         * @brief Renvoie le chemin vers le fichier du niveau correspondant à un numéro donné
         * @param num Le numéro du niveau
         * @return Le chemin vers le fichier de niveau
         */
        std::string getLevelByNum(int num) const;

        /**
         * @brief Renvoie la progression actuelle dans le jeu
         * @return La progression sous forme de liste de booléens (true = niveau réussi, false = niveau non réussi)
         */
        const std::vector<bool>& getProgression();

        /**
         * @brief Sauvegarde la progression actuelle dans le jeu
         * @param progression La progression à sauvegarder sous forme de liste de booléens (true = niveau réussi, false = niveau non réussi)
         */
        void saveProgression(const std::vector<bool>& progression);   

    private:
        const std::string levelsPath; ///< Chemin vers le dossier contenant les niveaux
        const std::string progressionPath; ///< Chemin vers le fichier de progression
        std::vector<std::string> levels; ///< Liste des niveaux
        std::vector<bool> progression; ///< Progression dans le jeu
        
        /**
         * @brief Charge les niveaux depuis le dossier spécifié lors de la création du LevelManager
         * @throw std::runtime_error si le dossier n'existe pas ou ne peut pas être ouvert
         */
        void loadLevels();

        /**
         * @brief Charge la progression depuis le dossier spécifié lors de la création du LevelManager
         * @throw std::runtime_error si le fichier de progression n'existe pas ou ne peut pas être ouvert
         */
        void loadProgression();

        /**
         * @brief Initialise la progression par défaut si le fichier de progression n'existe pas
         * @throw std::runtime_error si progressionPath n'est pas un dossier
         */
        void initProgression();
};

#endif // LEVEL_MANAGER_HPP