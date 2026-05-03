#include "brick.h"
#include "../States/arkanoid_impl.h"
#include "../Core/audio.h"


#include <stdio.h>

float BreakableBrick::m_maxHelth = 100;


BreakableBrick::BreakableBrick(b2Vec2 posCenter, b2Vec2 halfSize, ImColor color, float health)
    : IBrick(halfSize, color)
    , m_health(health)
{
    // --------- Physics engine ---------
    b2BodyDef brickDef = b2DefaultBodyDef();
    brickDef.type = b2_staticBody;
    brickDef.position = Physics::glfwToBox2dCoordinates(posCenter);
    brickDef.userData = this;
    
    m_bodyId = b2CreateBody(Physics::getWorld(), &brickDef);
    
    halfSize.x = Physics::PixelToMeter(halfSize.x);
    halfSize.y = Physics::PixelToMeter(halfSize.y);
    b2Polygon brickBox = b2MakeBox(halfSize.x, halfSize.y);
    b2ShapeDef brickShape = b2DefaultShapeDef();
    brickShape.userData = this;
    brickShape.enableContactEvents = true;
    
    brickShape.filter.categoryBits = CollisionCategories::Default;
    brickShape.filter.maskBits = CollisionCategories::DefaultMask;
    
    brickShape.density = 1.0f;
    brickShape.material.friction = 0.0f;
    b2CreatePolygonShape(m_bodyId, &brickShape, &brickBox);
    // --------- Physics engine ---------
}


void BreakableBrick::update(Arkanoid_Impl* game)
{
    if(!m_isAlive) 
    {
        game->markObjectForRemoval(this);
        return;
    }
}


void BreakableBrick::takeDamage(int damage)       
{
    Audio::enqueueSound(SoundId::BallHit);

    m_health -= damage;
    m_color.Value.w = m_health / m_maxHelth;

    if(m_health <= 0)
    {
        m_isAlive = false;
        Audio::enqueueSound(SoundId::DestroyBrick);
    }
}