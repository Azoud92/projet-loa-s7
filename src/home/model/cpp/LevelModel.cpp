#include "../hpp/LevelModel.hpp"

#include <regex>

LevelModel::LevelModel(const std::vector<std::string>& levels,
        const std::vector<bool>& unlockedLevels, int levelsPerPage)
    : levels{levels}, unlockedLevels{unlockedLevels}, levelsPerPage{levelsPerPage}, currentPage{0} {
        if (levels.size() != unlockedLevels.size()) {
            throw std::invalid_argument("levels et unlockedLevels doivent avoir la même taille");
        }
        else if (levelsPerPage <= 0) {
            throw std::invalid_argument("levelsPerPage doit être strictement positif");
        }
    }

const std::vector<bool> LevelModel::getProgressionForPage() const {
    std::pair<int, int> indexes = getPageIndexes();
    int start = indexes.first;
    int end = indexes.second;

    return std::vector<bool>(unlockedLevels.begin() + start, unlockedLevels.begin() + end);
}

const std::vector<std::string> LevelModel::getReadableLevelsForPage() const {
    std::regex regex("level(\\d+)\\.json");
    std::smatch match;

    std::vector<std::string> readableLevels;
    for (const std::string &level : getLevelsForPage()) {
        if (std::regex_search(level, match, regex)) {
            readableLevels.push_back("Niveau " + match[1].str());
        } else {
            readableLevels.push_back(level);
        }
    }

    return readableLevels;
}

void LevelModel::setProgression(const std::vector<bool> &unlockedLevels) {
    if (unlockedLevels.size() != this->unlockedLevels.size()) {
        throw std::invalid_argument("unlockedLevels doit avoir la même taille que la progression originale");
    }
    this->unlockedLevels = unlockedLevels;
    notifyAll();
}

int LevelModel::getTotalPages() const {
    return (levels.size() + levelsPerPage - 1) / levelsPerPage;
}

int LevelModel::getCurrentPage() const {
    return currentPage;
}

int LevelModel::getNbLevelsPerPage() const {
    return levelsPerPage;
}

const std::vector<std::string> LevelModel::getLevelsForPage() const {
    std::pair<int, int> indexes = getPageIndexes();
    int start = indexes.first;
    int end = indexes.second;

    return std::vector<std::string>(levels.begin() + start, levels.begin() + end);
}

void LevelModel::previousPage() {
    currentPage = (currentPage - 1 + getTotalPages()) % getTotalPages();
    notifyAll();
}

void LevelModel::nextPage() {
    currentPage = (currentPage + 1) % getTotalPages();
    notifyAll();
}

std::pair<int, int> LevelModel::getPageIndexes() const {
    int start = currentPage * levelsPerPage;
    int end = std::min(start + levelsPerPage, static_cast<int>(levels.size()));
    return { start, end };
}