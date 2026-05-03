#include "Physics.h"
#include "constants.h"

#include <stdio.h>

b2WorldId Physics::m_physicsWorldId;
float Physics::m_timeStep;
int Physics::m_subStepCount;


static int s_deathZoneMarker;                               // только чтобы иметь уникальный адрес
const void* DEATH_SEGMENT_USERDATA = &s_deathZoneMarker;

static int s_worldBorders;
const void* BORDERS_SEGMENT_USERDATA = &s_worldBorders;

// размеры мира в МЕТРАХ (НЕ в пикселях)
static constexpr float WORLD_W    = 32.0f;
static constexpr float WORLD_H    = 24.0f;
static constexpr float WALL_THICK = 1.0f;   // толщина стен

b2Vec2 Physics::glfwToBox2dCoordinates(b2Vec2 glfwCoordinate)
{
    glfwCoordinate.x *= Constants::m_physicsFactorPtoM;
    glfwCoordinate.y *= Constants::m_physicsFactorPtoM;
    glfwCoordinate.y -= 24.0f;
    glfwCoordinate.y *= -1;
    return glfwCoordinate;
}


b2Vec2 Physics::box2dToGlfwCoordinates(b2Vec2 Box2DCoordinate)
{
    Box2DCoordinate.y *= -1;
    Box2DCoordinate.y += 24.0f;
    Box2DCoordinate.x *= Constants::m_physicsFactorMtoP;
    Box2DCoordinate.y *= Constants::m_physicsFactorMtoP;
    return Box2DCoordinate;
}


b2Vec2 Physics::PixelToMeter(b2Vec2 vec)
{
    vec.x *= Constants::m_physicsFactorPtoM;
    vec.y *= Constants::m_physicsFactorPtoM;
    return vec;
}


float Physics::PixelToMeter(float scalar)
{
    return scalar*Constants::m_physicsFactorPtoM;
}


const b2WorldId& Physics::getWorld()
{
    return m_physicsWorldId;
}


Physics::Physics()
{    
    b2WorldDef worldDef = b2DefaultWorldDef();
    worldDef.gravity = b2Vec2 {0.0f, 0.0f};
    m_physicsWorldId = b2CreateWorld(&worldDef);
    m_timeStep = 1.0f / 60.0f;
    m_subStepCount = 4;

    b2BodyDef bodyDef = b2DefaultBodyDef();
    b2BodyId groundId = b2CreateBody( m_physicsWorldId, &bodyDef );

    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.enableContactEvents = true;            // for collision detection
 
    shapeDef.filter.categoryBits = CollisionCategories::Default;
    shapeDef.filter.maskBits = CollisionCategories::DefaultMask;
 
    {
        // В конструкторе Physics при создании нижнего сегмента:
        shapeDef.userData = const_cast<void*>(DEATH_SEGMENT_USERDATA);  // или const_cast при необходимости
        b2Segment segment = { { 0.0f, 0.0f }, { 32.0f, 0.0f } };
        b2CreateSegmentShape( groundId, &shapeDef, &segment );
    }
    shapeDef.userData = const_cast<void*>(BORDERS_SEGMENT_USERDATA);
    {
        b2Segment segment = { { 32.0f, 0.0f }, { 32.0f, 24.0f } };
        b2CreateSegmentShape( groundId, &shapeDef, &segment );
    }

    {
        b2Segment segment = { { 32.0f, 24.0f }, { 0.0f, 24.0f } };
        b2CreateSegmentShape( groundId, &shapeDef, &segment );
    }

    {
        b2Segment segment = { { 0.0f, 24.0f }, { 0.0f, 0.0f } };
        b2CreateSegmentShape( groundId, &shapeDef, &segment );
    }
}


Physics::~Physics()
{
    b2DestroyWorld(m_physicsWorldId);
    printf("Physics::~Physics()\n");
}


void Physics::stepSimulation()
{
    b2World_Step(m_physicsWorldId, m_timeStep, m_subStepCount);
}


b2ContactEvents Physics::contactEvents()
{
    return b2World_GetContactEvents(m_physicsWorldId);
}


void Physics::increaseVelocity(const b2BodyId& bodyId, float scale)       //  need correct
{
    if(B2_IS_NULL(bodyId) || !b2Body_IsValid(bodyId))
        return;

    b2Vec2 velocity = b2Body_GetLinearVelocity(bodyId);
    if(b2Length(velocity) == 0.0f)
    {
        b2Body_SetLinearVelocity(bodyId, b2Vec2{scale, 0}); // IF body not move
        return;
    }
    float newLength = b2Length(velocity) + scale;
    b2Vec2 unitVec = b2Normalize(velocity);
    velocity = b2MulSV(newLength, unitVec);
    b2Body_SetLinearVelocity(bodyId, velocity);
}


void Physics::setVelocity(b2BodyId bodyId, b2Vec2 velocity)     //  Add check for max velocity magnitude?
{
    if(B2_IS_NULL(bodyId) || !b2Body_IsValid(bodyId))
        return;

    velocity.x *= Constants::m_physicsFactorPtoM;
    velocity.y *= Constants::m_physicsFactorPtoM;
    b2Body_SetLinearVelocity(bodyId, velocity);
}


void Physics::setPosition(b2BodyId bodyId, b2Vec2 position)
{
    if(B2_IS_NULL(bodyId) || !b2Body_IsValid(bodyId))
        return;

    b2Vec2 box2dPos = Physics::glfwToBox2dCoordinates(position);
    b2Body_SetTransform(bodyId, box2dPos, b2Rot_identity);
}


b2Vec2 Physics::getVelocity(b2BodyId bodyId)
{
    if(B2_IS_NULL(bodyId) || !b2Body_IsValid(bodyId))
        return {0.0f, 0.0f};

    b2Vec2 velocity = b2Body_GetLinearVelocity(bodyId);
    velocity.x *= Constants::m_physicsFactorMtoP;
    velocity.y *= Constants::m_physicsFactorMtoP;
    return velocity; 
}


b2Vec2 Physics::getPosition(b2BodyId bodyId)
{
    if(B2_IS_NULL(bodyId) || !b2Body_IsValid(bodyId))
        return {-1.0f, -1.0f};                          //  It's mean error, i use only positive values.

    b2Vec2 position = b2Body_GetPosition(bodyId);
    position = box2dToGlfwCoordinates(position);
    return position;
}


void Physics::horizontalReflectVelocity(const b2BodyId& bodyId)       //  need correct
{
    b2Vec2 velocity = b2Body_GetLinearVelocity(bodyId);
    velocity.x *= -1;
    b2Body_SetLinearVelocity(bodyId, velocity);
}