#include "levelManager.h"
#include <fstream>
#include <sstream>
#include <stdexcept>


LevelManager::LevelManager()
    : m_currentLevelIndex(0)
{
}


void LevelManager::createRandomLevels(int levelsCount, const Constants::ArkanoidSettings& settings)
{
    m_levels.clear();
    m_currentLevelIndex = 0;
    for(int i = 0; i < levelsCount; i++)
    {
        LevelData level = generateRandomLevel(settings);
        level.levelNumber = i+1;
        m_levels.push_back(level);
    }
}


const LevelData& LevelManager::getCurrentLevel() const
{
    return m_levels[m_currentLevelIndex];
}


bool LevelManager::nextLevel()
{
    if (m_currentLevelIndex + 1 < m_levels.size()) {
        m_currentLevelIndex++;
        return true;
    }
    return false;   // Все уровни пройдены
}