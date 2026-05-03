#ifndef LEVELINIT_H_SENTRY
#define LEVELINIT_H_SENTRY


#include "../Entities/entityManager.h"
#include "levelData.h"
#include "constants.h"


void createGameEntyties(EntityManager& entityManager, const LevelData& levelData);
LevelData generateRandomLevel(const Constants::ArkanoidSettings& settings);


#endif