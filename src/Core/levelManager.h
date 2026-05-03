#ifndef LEVELMANAGER_H_SENTRY
#define LEVELMANAGER_H_SENTRY


#include "levelData.h"
#include "levelInit.h"


#include <vector>
#include <string>
#include <cstddef>


class LevelManager {
public:
    LevelManager();
    ~LevelManager() {};
    LevelManager(const LevelManager& other) = delete;
    LevelManager& operator=(const LevelManager& other) = delete;
    LevelManager(LevelManager&& other) = delete;
    LevelManager& operator=(LevelManager&& other) = delete;
    

    size_t getCurrentLevelNumber() const { return m_currentLevelIndex + 1; }
    size_t getTotalLevels() const { return m_levels.size(); }

    void createRandomLevels(int levelsCount, const Constants::ArkanoidSettings& settings);
    
    // Получить текущий уровень
    const LevelData& getCurrentLevel() const;
    
    // Перейти на следующий уровень
    bool nextLevel();

private:
    std::vector<LevelData> m_levels;
    size_t m_currentLevelIndex;
};

#endif