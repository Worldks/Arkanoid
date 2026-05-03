#ifndef GAME_OBJECT_H_SENTRY
#define GAME_OBJECT_H_SENTRY


#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui/imgui.h>


#include <vector>


#include "../Core/Physics.h"


enum class gameObjectType { brick,          ball,       carriage, bonus };
enum class gameBonusType  { widthCarriage,  extraLife,  addBalls        };
class Arkanoid_Impl;


class gameObject
{
protected:
    bool m_isAlive;
    ImColor m_color;
    b2BodyId m_bodyId;
    gameObjectType m_type;
    b2Vec2 m_prevPosition;
    b2Vec2 m_currPosition;
public:
    gameObject(const gameObject&) = delete;
    gameObject& operator=(const gameObject&) = delete;

    explicit gameObject(bool isAlive, ImColor color, gameObjectType type)
    : m_isAlive(isAlive)
    , m_color(color)
    , m_bodyId(b2_nullBodyId)
    , m_type(type)
    {}

    virtual ~gameObject() 
    {
        if(B2_IS_NON_NULL(m_bodyId))
        {
            if(b2Body_IsValid(m_bodyId))
            {
                b2DestroyBody(m_bodyId);
            }
            m_bodyId = b2_nullBodyId;
        }
    }

    virtual void update(Arkanoid_Impl* game) = 0;
    virtual void render(ImDrawList &draw_list, const ImVec2& world_to_screen, float alpha) = 0;

    virtual void processInput() {};

    gameObjectType  getObjectType()     const   { return m_type; }
    b2BodyId        getBodyId()         const   { return m_bodyId; }
    b2Vec2          getPosition()       const   { return Physics::getPosition(m_bodyId); }
    b2Vec2          getVelocity()       const   { return Physics::getVelocity(m_bodyId); }
    b2Vec2          getPrevPosition()   const   { return m_prevPosition; }
    b2Vec2          getCurrPosition()   const   { return m_currPosition; }
    ImColor         getColor()          const   { return m_color; }
    bool            isAlive()           const   { return m_isAlive; }

    void            markAsDead()                { m_isAlive = false; }
    void            setColor(ImColor color)     { m_color = color; }
};


class Ball : public gameObject
{
    float m_radius;
public:
    explicit Ball(b2Vec2 posCenter, float radius, b2Vec2 velocity); 

    void update(Arkanoid_Impl* game) override;
    void render(ImDrawList &draw_list, const ImVec2& world_to_screen, float alpha) override;

    void setVelocity(b2Vec2 velocity);
    void setPosition(b2Vec2 position);
    float getRadius() const { return m_radius; }
};


class Carriage : public gameObject
{
    b2Vec2 m_halfSize;
    float m_acceleration;
    std::vector<Ball*> m_balls;
public:
    explicit Carriage(b2Vec2 posCenter, b2Vec2 halfSize, float acceleration); 

    void processInput() override;
    void update(Arkanoid_Impl* game) override;
    void render(ImDrawList &draw_list, const ImVec2& world_to_screen, float alpha) override;

    void faceBall(Ball& ball) const;
    void applyBonus(gameBonusType bonusType);
    b2Vec2 getHalfSize();

private:
    void applyWidthBonus(float addHalfWidth);
    void applyBallsBonus(unsigned int numberOfballs, float spee);
};


class Bonus : public gameObject
{
protected:
    b2Vec2 m_halfSize;
    gameBonusType m_bonusType;
public:
    explicit Bonus(b2Vec2 posCenter, b2Vec2 halfSize, float speedFall, gameBonusType bonusType); 

    gameBonusType getBonusType() { return m_bonusType; } 

    void update(Arkanoid_Impl* game) override;
    void render(ImDrawList &draw_list, const ImVec2& world_to_screen, float alpha) override;
};


#endif