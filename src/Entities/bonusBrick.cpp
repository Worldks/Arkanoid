#include "brick.h"
#include "../States/arkanoid_impl.h"


BonusBrick::BonusBrick(b2Vec2 posCenter, b2Vec2 halfSize, float health, gameBonusType bonusType)
    : BreakableBrick(posCenter, halfSize, Constants::gameObjectColors::bonusBrick, health)
    , m_bonusType(bonusType)
{
}


void BonusBrick::update(Arkanoid_Impl* game)
{
    if(!m_isAlive)
    {
        b2Vec2 pos = Physics::getPosition(m_bodyId);
        b2Vec2 halfSize = m_halfSize;
        halfSize.x /= 2.0;
        halfSize.y /= 2.0;
        game->addEntity(new Bonus(pos, halfSize, 180.0f, m_bonusType));
        game->markObjectForRemoval(this);
    }
}
