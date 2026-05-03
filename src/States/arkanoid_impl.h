#ifndef ARKANOID_H_SENTRTY
#define ARKANOID_H_SENTRTY


#include "state.h"
#include "../Entities/gameObject.h"
#include "../Entities/entityManager.h"
#include "../Core/levelManager.h"
#include "../Core/constants.h"


#include <vector>


const int maxLifes = 7;


class Arkanoid_Impl : public State
{
public:
    enum Status{ READY, PLAYING, PAUSED, GAME_OVER, GAME_WIN};

    Arkanoid_Impl();
    ~Arkanoid_Impl();
    Arkanoid_Impl(const Arkanoid_Impl& other)=delete;
    Arkanoid_Impl& operator=(const Arkanoid_Impl& other) = delete;
    Arkanoid_Impl(Arkanoid_Impl&& other) = delete;
    Arkanoid_Impl& operator=(Arkanoid_Impl&& other) = delete;

    void handleInput() override;
    void update(double elapsedTime) override;
    void draw() override;

    void addEntity(gameObject* obj);
    void markObjectForRemoval(gameObject* obj);
    void resetGame();

private:
    void handleCollision();
    void handleSensors();
    void clearEntities();
    void updateEntities();
    void checkFallenBalls();
    void spawnBall();
    void startBall();
    void checkLevelComplete();
    void loadCurrentLevel();

    Constants::ArkanoidSettings m_settings;
    EntityManager               m_entityManager;
    LevelManager                m_levelManager;
    std::vector<Bonus*>         m_caughtedBonusesPerFrame;
    Status                      m_status;
    const double                m_fixedTimeStep = 1.0 / 60.0;
    double                      m_accumulatorTime;
    int                         m_lifes;
    bool                        m_running;
           
};


#endif