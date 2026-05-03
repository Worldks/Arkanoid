#include "brick.h"
#include "../Core/audio.h"
#include "../States/arkanoid_impl.h"


#include <cstddef>


BallsBrick::BallsBrick(b2Vec2 posCenter, b2Vec2 halfSize, float health, unsigned int numberOfBalls)
    : BreakableBrick(posCenter, halfSize, Constants::gameObjectColors::ballsBrick, health)
    , m_numberOfBalls(numberOfBalls)
{
    m_ballsInBrick.reserve(m_numberOfBalls);
    for(int i = 0; i < m_numberOfBalls; i++) {
        m_ballsInBrick.push_back(new Ball(posCenter, 10.0f, {0.0f, -20.0f}));
        b2Body_Disable(m_ballsInBrick[i]->getBodyId());    
    }
}


void BallsBrick::update(Arkanoid_Impl* game)
{
    if(!m_isAlive) {
        for(size_t i = 0; i < m_ballsInBrick.size(); i++) {
            b2Body_Enable(m_ballsInBrick[i]->getBodyId());
            // ПРИНУДИТЕЛЬНО ПРОБУЖДАЕМ ТЕЛО
            float spread = (i - (m_ballsInBrick.size()-1)/2.0f) * 2.0f; // Разброс по X
            b2Body_SetLinearVelocity(m_ballsInBrick[i]->getBodyId(), {spread, -20.0f});
            game->addEntity(m_ballsInBrick[i]);
        }
        game->markObjectForRemoval(this);
        return; 
    }
}