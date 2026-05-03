#include "brick.h"
#include "../Core/audio.h"


UnbreakableBrick::UnbreakableBrick(b2Vec2 posCenter, b2Vec2 halfSize)
    : IBrick(halfSize, Constants::gameObjectColors::unbreakableBrick)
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


void UnbreakableBrick::takeDamage(int /*damage*/)       //  Call when hit ball
{
    Audio::enqueueSound(SoundId::HitUnbreakableBrick);
}