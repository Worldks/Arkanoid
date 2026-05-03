#include "gameObject.h"
#include "../Core/constants.h"
#include "../Core/Physics.h"

#include <stdio.h>
#include <math.h>


Ball::Ball(b2Vec2 posCenter, float radius, b2Vec2 velocity)
    : gameObject(true, Constants::gameObjectColors::balls, gameObjectType::ball)
    , m_radius(radius)
{
    // --------- Physics engine ---------
    b2BodyDef ballDef = b2DefaultBodyDef();
    ballDef.type = b2_dynamicBody;
    ballDef.position = Physics::glfwToBox2dCoordinates(posCenter);
    ballDef.linearVelocity = Physics::PixelToMeter(velocity);
    ballDef.gravityScale = 0.0f;
    ballDef.enableSleep = false;
    ballDef.isBullet = true;
    ballDef.userData = this;
    m_bodyId = b2CreateBody(Physics::getWorld(), &ballDef);

    radius = Physics::PixelToMeter(m_radius);
    b2Circle ballCircle = {{0, 0}, radius};
    b2ShapeDef ballShape = b2DefaultShapeDef();
    ballShape.userData = this;
    ballShape.enableContactEvents = true;
    
    // Отключаем коллизию шар–шар
    ballShape.filter.categoryBits = CollisionCategories::Ball;
    ballShape.filter.maskBits = CollisionCategories::Default;
    ballShape.filter.groupIndex = 0;

    ballShape.density = 1.0f;
    ballShape.material.restitution = 1.0f;
    ballShape.material.friction = 0.0f;
    b2CreateCircleShape(m_bodyId, &ballShape, &ballCircle);
    // --------- Physics engine ---------

    m_prevPosition = posCenter;
    m_currPosition = m_prevPosition;
}


void Ball::update(Arkanoid_Impl* /*game*/)
{
    m_prevPosition = m_currPosition;
    m_currPosition = Physics::getPosition(m_bodyId);

    b2Vec2 ballVelocity = b2Body_GetLinearVelocity(m_bodyId);  
    if(b2Length(ballVelocity) >= 200.0f)
    {
        b2Vec2 norm = b2Normalize(ballVelocity);
        ballVelocity = b2MulSV(200.0f, norm);
        b2Body_SetLinearVelocity(m_bodyId, ballVelocity);
    }
}


void Ball::render(ImDrawList &draw_list, const ImVec2& world_to_screen, float alpha)
{
    /*
    b2Vec2 pos = Physics::getPosition(m_bodyId);
    pos.x *= world_to_screen.x;
    pos.y *= world_to_screen.y;
    float screen_radius = m_radius * (std::min)(world_to_screen.x, world_to_screen.y);
    draw_list.AddCircleFilled(ImVec2(pos.x, pos.y), screen_radius, m_color);

    // интерполяция между prev и current
    renderPos = prevPosition * (1.0 - alpha) + currentPosition * alpha;
    */

    // интерполяция между prev и current
    b2Vec2 renderPosition = m_prevPosition * (1.0f - alpha) + m_currPosition * alpha;
    renderPosition.x *= world_to_screen.x;
    renderPosition.y *= world_to_screen.y;

    float screen_radius = m_radius * (std::min)(world_to_screen.x, world_to_screen.y);
    draw_list.AddCircleFilled(ImVec2(renderPosition.x, renderPosition.y), screen_radius, m_color);
}


void Ball::setVelocity(b2Vec2 velocity)
{
    Physics::setVelocity(m_bodyId, velocity);
}


void Ball::setPosition(b2Vec2 position)
{
    Physics::setPosition(m_bodyId, position);
}