#include "gameObject.h"
#include "../States/arkanoid_impl.h"
#include "../Core/constants.h"
#include "../Core/audio.h"


#include <cstddef>
#include <math.h>
#include <stdio.h>
#include <vector>


Carriage::Carriage(b2Vec2 posCenter, b2Vec2 halfSize, float acceleration)
    : gameObject(true, Constants::gameObjectColors::carriage, gameObjectType::carriage)
    , m_halfSize(halfSize)
    , m_acceleration(acceleration)
{
    // --------- Physics engine ---------
    b2BodyDef carriageDef = b2DefaultBodyDef();
    carriageDef.type = b2_kinematicBody;
    carriageDef.gravityScale = 0.0f;
    carriageDef.allowFastRotation = false;
    carriageDef.motionLocks = b2MotionLocks{false, true, true};
    carriageDef.position = Physics::glfwToBox2dCoordinates(posCenter);
    carriageDef.userData = this;
    carriageDef.linearVelocity = {0.0f, 0.0f};
    carriageDef.enableSleep = false;

    m_bodyId = b2CreateBody(Physics::getWorld(), &carriageDef);

    halfSize.x = Physics::PixelToMeter(halfSize.x);
    halfSize.y = Physics::PixelToMeter(halfSize.y);
    b2Polygon carriageBox = b2MakeBox(halfSize.x, halfSize.y);
    b2ShapeDef carriageShape = b2DefaultShapeDef();
    carriageShape.userData = this;
    carriageShape.enableContactEvents = true;
    carriageShape.enableSensorEvents = true;

    carriageShape.filter.categoryBits = CollisionCategories::Default | CollisionCategories::Carriage;
    carriageShape.filter.maskBits = CollisionCategories::CarriageMask;

    carriageShape.density = 1.0f;
    carriageShape.material.restitution = 1.0f;
    carriageShape.material.friction = 0.0f;
    b2CreatePolygonShape(m_bodyId, &carriageShape,&carriageBox);
    // --------- Physics engine ---------

    m_prevPosition = posCenter;
    m_currPosition = m_prevPosition;

    m_balls.reserve(10);
}


void Carriage::processInput()
{
    b2Vec2 carriagePosition = Physics::getPosition(m_bodyId);
    //printf("Carriage Position (%f, %f)\n", carriagePosition.x, carriagePosition.y);
    //printf("Carriage halfSize (%f, %f)\n", m_halfSize.x, m_halfSize.y);
    //printf("Carriage halfSize Physics (%f, %f)\n", m_halfSize.x*0.04, m_halfSize.y*0.04);
    if (ImGui::IsKeyDown(ImGuiKey_A) && carriagePosition.x >= (m_halfSize.x)) 
    {
        if(carriagePosition.x != (m_halfSize.x))
        Physics::setVelocity(m_bodyId, {-m_acceleration, 0.0f});
    } 
    else if (ImGui::IsKeyDown(ImGuiKey_D) && carriagePosition.x <= (Constants::ArkanoidSettings::world_size.x - m_halfSize.x)) 
    {
        Physics::setVelocity(m_bodyId, {m_acceleration, 0.0f});
    } 
    else
    {
        Physics::setVelocity(m_bodyId, b2Vec2{0.0f, 0.0f});
    }
}


void Carriage::update(Arkanoid_Impl* game)
{
    m_prevPosition = m_currPosition;
    m_currPosition = Physics::getPosition(m_bodyId);

    if(m_balls.size() != 0)
    {
        for(size_t i = 0; i < m_balls.size(); i++)
        {
            game->addEntity(m_balls[i]);
        }
        m_balls.clear();
    }
}


void Carriage::render(ImDrawList &draw_list, const ImVec2& world_to_screen, float alpha)
{
    // интерполяция между prev и current
    b2Vec2 renderPosition = m_prevPosition * (1.0f - alpha) + m_currPosition * alpha;

    ImVec2 p_min = ImVec2((renderPosition.x - m_halfSize.x) * world_to_screen.x,
                          (renderPosition.y - m_halfSize.y) * world_to_screen.y);
    ImVec2 p_max = ImVec2((renderPosition.x + m_halfSize.x) * world_to_screen.x,
                          (renderPosition.y + m_halfSize.y) * world_to_screen.y);
    draw_list.AddRectFilled(p_min, p_max, m_color);

    
}


b2Vec2 Carriage::getHalfSize()
{
    return m_halfSize;
}


void Carriage::applyBonus(gameBonusType bonusType)
{
    switch (bonusType)
    {
        case gameBonusType::widthCarriage:
            applyWidthBonus(10.0f);
            break;
        case gameBonusType::addBalls:
            applyBallsBonus(1, 200.0f);
            break;
        case gameBonusType::extraLife:
            break;
    }
}


void Carriage::faceBall(Ball& ball) const
{
    b2Vec2 ball_position = ball.getPosition();
    b2Vec2 carriage_position = this->getPosition();

    // Расстояние от центра каретки (нормализованное: -1 = левый край, +1 = правый край)
    float hitDist = ball_position.x - carriage_position.x;
    float normalizedHitDist = hitDist / m_halfSize.x;
    normalizedHitDist = fmaxf(-1.0f, fminf(1.0f, normalizedHitDist));

    const float deadZone = 0.15f;

    if (fabsf(normalizedHitDist) < deadZone)
    {
        normalizedHitDist = 0.0f;   //  При попадании в "центр" не вмешиваемся
    }
    else
    {
        float delta = (normalizedHitDist > 0) ? 1.0f : -1.0f;
        normalizedHitDist = delta * (fabsf(normalizedHitDist) - deadZone) / (1.0f - deadZone);
    }
    
    // Максимальный угол отклонения (радианы)
    const float maxAngle = (float)M_PI / 3.0f; // 60°

    // Поворот К центру: справа - угол отрицательный, слева - положительный
    float applyAngle = -normalizedHitDist * maxAngle;

    // Текущая скорость шара (в пикселях/сек)
    b2Vec2 velocity = ball.getVelocity();
    float speed = b2Length(velocity);

    // Если скорость почти нулевая — задаём базовую вверх
    if (speed < 1.0f)
    {
        velocity = b2Vec2{0.0f, -200.0f};
        speed = 200.0f;
    }

    // Нормализуем и поворачиваем направление
    b2Vec2 dir = b2Normalize(velocity);
    b2Rot rotation = b2MakeRot(applyAngle);
    b2Vec2 newDirection = b2RotateVector(rotation, dir);

    // Восстанавливаем модуль скорости (можно добавить буст, если нужно)
    const float speedBoost = 1.04f;     // 4%
    b2Vec2 newVelocity = b2MulSV(speed * speedBoost, newDirection);

    // Гарантируем, что шар летит ВВЕРХ (y < 0 в вашей системе)
    if (newVelocity.y > 0.0f)
        newVelocity.y = -fabsf(newVelocity.y);
    // --- Минимальная вертикальная составляющая ---
    if (speed > 0.0f)
    {
        const float minVerticalRatio = 0.35f;// минимум 35% скорости по вертикали
        float minVy = speed * minVerticalRatio;
        float vx = newVelocity.x;
        float vy = newVelocity.y;

        // На всякий случай ещё раз убеждаемся что летим вверх
        if (vy > 0.0f)
        vy = -vy;
        if (fabsf(vy) < minVy)
        {
            float newVy = -minVy;  // строго вверх
            float signX = (vx >= 0.0f) ? 1.0f : -1.0f;
            float newVxSquared = speed * speed - newVy * newVy;
            float newVx = (newVxSquared > 0.0f) ? sqrtf(newVxSquared) : 0.0f;
            newVx *= signX;
            vx = newVx;
            vy = newVy;
        }
        newVelocity.x = vx;
        newVelocity.y = vy;
    }
    // Применяем итоговую скорость
    Physics::setVelocity(ball.getBodyId(), newVelocity);
    Audio::enqueueSound(SoundId::CarriageHit);
}


void Carriage::applyWidthBonus(float addHalfWidth)
{
    // Update render/movement bounds (they use m_halfWidth in pixels)
    const float minHalfWidth = Constants::ArkanoidSettings::carriage_width_min * 0.5f;
    const float maxHalfWidth = Constants::ArkanoidSettings::world_size.x * 0.5f - 5.0f;
    
    if (m_halfSize.x >= maxHalfWidth)
    {
        return;
    }

    m_halfSize.x += addHalfWidth;
    if (m_halfSize.x < minHalfWidth) m_halfSize.x = minHalfWidth;
    if (m_halfSize.x > maxHalfWidth) m_halfSize.x = maxHalfWidth;
    // Rebuild Box2D shape with new size
    if (B2_IS_NULL(m_bodyId) || !b2Body_IsValid(m_bodyId))
        return;

    // Удаляем старые формы каретки при зменении размера
    const int shapeCount = b2Body_GetShapeCount(m_bodyId);
    if (shapeCount > 0)
    {
        std::vector<b2ShapeId> shapeIds((size_t)shapeCount);
        const int got = b2Body_GetShapes(m_bodyId, shapeIds.data(), shapeCount);
        for (int i = 0; i < got; ++i)
        {
            if (b2Shape_IsValid(shapeIds[i]))
                b2DestroyShape(shapeIds[i], true);
        }
    }
    float halfWidth = Physics::PixelToMeter(m_halfSize.x);
    float halfHeight = Physics::PixelToMeter(m_halfSize.y);
    b2Polygon carriageBox = b2MakeBox(halfWidth, halfHeight);
    b2ShapeDef carriageShape = b2DefaultShapeDef();
    carriageShape.userData = this;
    carriageShape.enableContactEvents = true;
    carriageShape.enableSensorEvents = true;
    
    carriageShape.filter.categoryBits = CollisionCategories::Default | CollisionCategories::Carriage;
    carriageShape.filter.maskBits = CollisionCategories::CarriageMask;
    
    carriageShape.density = 1.0f;
    carriageShape.material.restitution = 1.0f;
    carriageShape.material.friction = 0.0f;
    b2CreatePolygonShape(m_bodyId, &carriageShape, &carriageBox);
    Audio::enqueueSound(SoundId::CarriageWidth);
}


void Carriage::applyBallsBonus(unsigned int numberOfBalls, float speed)
{
    b2Vec2 pos = Physics::getPosition(m_bodyId);
    for(size_t i = 0; i < numberOfBalls; i++)
    {
        m_balls.push_back(new Ball({pos.x, pos.y-m_halfSize.y-10.0f}, 10.0, {0.0, speed}));
    }
}