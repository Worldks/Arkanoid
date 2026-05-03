#ifndef BRICK_H_SENTRY
#define BRICK_H_SENTRY


#include "gameObject.h"
#include "../Core/constants.h"


#include <vector>


class IBrick : public gameObject                    //  Abstract class for all Bricks in game
{
protected:
    b2Vec2 m_halfSize;
public:
    explicit IBrick(b2Vec2 halfSize, ImColor color)
    : gameObject(true, color, gameObjectType::brick)
    , m_halfSize(halfSize)
    {}

    void render(ImDrawList &draw_list, const ImVec2& world_to_screen, float /*alpha*/)  override
    {
        b2Vec2 pos = Physics::getPosition(m_bodyId);
        ImVec2 p_min = ImVec2((pos.x - m_halfSize.x) * world_to_screen.x,
                              (pos.y - m_halfSize.y) * world_to_screen.y);
        ImVec2 p_max = ImVec2((pos.x + m_halfSize.x) * world_to_screen.x,
                              (pos.y + m_halfSize.y) * world_to_screen.y);
        draw_list.AddRectFilled(p_min, p_max, m_color);
    }

    virtual void takeDamage(int damage) = 0;
    virtual bool isBreakable() { return false; }
};


class UnbreakableBrick : public IBrick
{
public:
    explicit UnbreakableBrick(b2Vec2 posCenter, b2Vec2 halfSize); 

    void update(Arkanoid_Impl* /*game*/) override {};
    void takeDamage(int damage) override;
};


class BreakableBrick : public IBrick
{
protected:
    static float m_maxHelth;
    float m_health;
public:
    explicit BreakableBrick(b2Vec2 posCenter, b2Vec2 halfSize, ImColor color, float health);

    bool isBreakable() override { return true; }
    void update(Arkanoid_Impl* game) override;
    void takeDamage(int damage) override;
};


class BallsBrick : public BreakableBrick
{
    int m_numberOfBalls;
    std::vector<Ball*> m_ballsInBrick;
    public:
    explicit BallsBrick(b2Vec2 posCenter, b2Vec2 halfSize, float health, unsigned int numberOfBalls);

    void update(Arkanoid_Impl* game) override;
};


class BonusBrick : public BreakableBrick
{
    gameBonusType m_bonusType;
public:
    explicit BonusBrick(b2Vec2 posCenter, b2Vec2 halfSize, float health, gameBonusType bonusType);

    gameBonusType getBonusType() { return m_bonusType; } 

    void update(Arkanoid_Impl* game) override;
};


#endif