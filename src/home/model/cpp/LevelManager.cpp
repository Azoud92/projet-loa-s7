#include "../hpp/LevelManager.hpp"

#include <dirent.h>
#include "../../../utils/hpp/json.hpp"
#include <fstream>
#include <sys/stat.h>

LevelManager::LevelManager(const std::string& levelsPath, const std::string& progressionPath)
    : levelsPath{levelsPath}, progressionPath{progressionPath} {
        loadLevels();
        loadProgression();
    }

const std::vector<std::string>& LevelManager::getLevels() {
    return levels;
}

std::string LevelManager::getLevelByNum(int num) const {
    if (num < 0 || num >= static_cast<int>(levels.size())) {
        throw std::out_of_range("Numéro de niveau invalide");
    }
    return levels[num];
}

const std::vector<bool>& LevelManager::getProgression() {
    return progression;
}

void LevelManager::saveProgression(const std::vector<bool>& progression) {
    nlohmann::json json;
    for (int i = 1; i <= static_cast<int>(progression.size()); i++) {
        json["progression"][std::to_string(i)] = progression[i - 1];
    }

    std::ofstream file{progressionPath};
    if (!file.is_open()) {
        throw std::runtime_error("Erreur : Impossible d'ouvrir le fichier de progression pour l'écriture : " + progressionPath);
    }
    file << json.dump(4);
    this->progression = progression;
}

void LevelManager::loadLevels() {
    if (!levels.empty()) {
        return;
    }

    DIR* dir = opendir(levelsPath.c_str());

    if (!dir) {
        throw std::runtime_error("Erreur : Impossible d'ouvrir le dossier des niveaux" + levelsPath);
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string filename = entry->d_name;
        if (filename.size() > 5 && filename.substr(filename.size() - 5) == ".json") {
            levels.push_back(levelsPath + "/" + filename);
        }
    }
    closedir(dir);

    std::sort(levels.begin(), levels.end());
}

void LevelManager::loadProgression() {
    if (!progression.empty()) {
        return;
    }

    initProgression();

    std::ifstream file{progressionPath};
    if (!file.is_open()) {
        throw std::runtime_error("Erreur : Impossible d'ouvrir le fichier de progression pour la lecture : " + progressionPath);
    }

    nlohmann::json json;
    file >> json;
    int nbLevels = static_cast<int>(levels.size());
    progression.resize(nbLevels, false);
    for (int i = 1; i <= nbLevels; i++) {
        progression[i - 1] = json["progression"].value(std::to_string(i), false);
    }

    /*
     * Si on ajoute des nouveaux niveaux .json alors qu'une progression existe déjà,
     * on les ajoute à la progression en tant que niveaux non débloqués
     */
    if (progression.size() < levels.size()) {
        progression.resize(levels.size(), false);
        saveProgression(progression);
    }
}

void LevelManager::initProgression() {
    if (levels.empty()) {
        loadLevels();
    }

    struct stat info;
    if (stat("src/data", &info) != 0) {
        mkdir("src/data", 0755);
    } else if (!(info.st_mode & S_IFDIR)) {
        throw std::runtime_error("'src/data' existe mais n'est pas un dossier");
    }

    std::ifstream file(progressionPath);
    if (!file.is_open()) { 
        // Si le fichier n'existe pas, on crée une progression par défaut
        int nbLevels = static_cast<int>(levels.size());
        std::vector<bool> progression(nbLevels, false);
        if (nbLevels > 0) {
            progression[0] = true; // Le premier niveau est débloqué par défaut
        }
        saveProgression(progression);
    }
}