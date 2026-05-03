#include "gameObject.h"
#include "../States/arkanoid_impl.h"


Bonus::Bonus(b2Vec2 posCenter, b2Vec2 halfSize, float speedFall, gameBonusType bonusType)
    : gameObject(true, Constants::gameObjectColors::getBonusColor(bonusType), gameObjectType::bonus)
    , m_halfSize(halfSize)
    , m_bonusType(bonusType)
{
    // --------- Physics engine ---------
    b2BodyDef bonusDef = b2DefaultBodyDef();
    bonusDef.type = b2_dynamicBody;
    speedFall = Physics::PixelToMeter(speedFall);
    bonusDef.position = {Physics::glfwToBox2dCoordinates(posCenter)};
    bonusDef.linearVelocity = {0.0f, -speedFall};
    bonusDef.userData = this;

    m_bodyId = b2CreateBody(Physics::getWorld(), &bonusDef);
    
    halfSize.x = Physics::PixelToMeter(halfSize.x);
    halfSize.y = Physics::PixelToMeter(halfSize.y);
    b2Polygon bonusBox = b2MakeBox(halfSize.x, halfSize.y);
    b2ShapeDef bonushape = b2DefaultShapeDef();
    bonushape.userData = this;
    bonushape.isSensor = true;
    bonushape.enableSensorEvents = true;

    bonushape.filter.categoryBits = CollisionCategories::Bonus;
    bonushape.filter.maskBits = CollisionCategories::Carriage;

    b2CreatePolygonShape(m_bodyId, &bonushape, &bonusBox);
    // --------- Physics engine ---------

    m_prevPosition = posCenter;
    m_currPosition = m_prevPosition;
}


void Bonus::update(Arkanoid_Impl* game)
{
    m_prevPosition = m_currPosition;
    m_currPosition = Physics::getPosition(m_bodyId);

    if(m_currPosition.y >= Constants::ArkanoidSettings::world_size.y-m_halfSize.y)
    {
        m_isAlive = false;
    }

    if(!m_isAlive)
    {
        game->markObjectForRemoval(this);
    }
}


void Bonus::render(ImDrawList &draw_list, const ImVec2& world_to_screen, float alpha)
{
    // интерполяция между prev и current
    b2Vec2 renderPosition = m_prevPosition * (1.0f - alpha) + m_currPosition * alpha;

    ImVec2 p_min = ImVec2((renderPosition.x - m_halfSize.x) * world_to_screen.x,
        (renderPosition.y - m_halfSize.y) * world_to_screen.y);
    ImVec2 p_max = ImVec2((renderPosition.x + m_halfSize.x) * world_to_screen.x,
        (renderPosition.y + m_halfSize.y) * world_to_screen.y);
    draw_list.AddRectFilled(p_min, p_max, m_color);
}
