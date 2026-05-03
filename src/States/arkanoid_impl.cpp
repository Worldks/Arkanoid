#include "arkanoid_impl.h"
#include "../Entities/brick.h"
#include "../Core/levelInit.h"
#include "../Core/game.h"


#include <imgui/imgui.h>
#include <imgui/imgui_internal.h>
#include <imgui/backends/imgui_impl_glfw.h>
#include <imgui/backends/imgui_impl_opengl3.h>


Arkanoid_Impl::Arkanoid_Impl()
    : m_status(READY)
    , m_accumulatorTime(0.0f)
    , m_lifes(5)
    , m_running(true)
    
{
    m_caughtedBonusesPerFrame.reserve(32);
}


Arkanoid_Impl::~Arkanoid_Impl()
{
    clearEntities();        //  sigsev    Destructor Physics вызывается раньше. Мир уничтожается -> не будут корректно работать деструкторы игровых обьектов
}


void Arkanoid_Impl::handleInput()
{
    if(ImGui::IsKeyPressed(ImGuiKey_Escape, false))
    {
        Game::getInstance().setCurrentState("PauseGame");
    }
    else if(ImGui::IsKeyPressed(ImGuiKey_R, false))
    {
        resetGame();
    }
    else if(ImGui::IsKeyPressed(ImGuiKey_P, false))
    {
        m_running = !m_running;
    }
    else if(m_status == READY && ImGui::IsKeyPressed(ImGuiKey_Enter, false))
    {
        m_status = PLAYING;
        startBall();
    }

    //  Carriage moving
    Carriage* carriage = m_entityManager.findCarriage();
    if (carriage)
    {
        carriage->processInput();
    }
    else
    {
        printf("Can't find carriage.\n");
    }
}


void Arkanoid_Impl::update(double elapsedTime)      // Need check elapsed time for Physics simulation improve
{
    if (!m_running) return;

    if (elapsedTime > 0.25) 
    {
        elapsedTime = 0.25;
    }
 
    switch(m_status)
    {
        case READY:
        {
            handleCollision();
            Carriage* carriage = m_entityManager.findCarriage();
            Ball* startBall = m_entityManager.findBall();
            if(!carriage  || !startBall)
            {
                printf("Can't find carriage or start ball.\n");
                return;
            }
            b2Vec2 newBallPosition  = {carriage->getPosition().x, carriage->getPosition().y - 3*startBall->getRadius()};
            startBall->setPosition(newBallPosition);
            updateEntities(); 
            m_entityManager.sync();
            break;
        }
        case PLAYING:
            m_accumulatorTime += elapsedTime;

            while (m_accumulatorTime >= m_fixedTimeStep)
            {
                handleCollision();
                handleSensors();
                updateEntities(); 
                m_entityManager.sync();
                checkFallenBalls();
                checkLevelComplete();
                m_accumulatorTime -= m_fixedTimeStep;
            }
            break;
        default:
            break;
    }

}


void Arkanoid_Impl::draw()
{
    ImDrawList* bg_drawlist = ImGui::GetBackgroundDrawList();

    if (m_status == GAME_OVER)
    {
        ImVec2 displaySize = ImGui::GetIO().DisplaySize;
        bg_drawlist->AddRectFilled(ImVec2(0, 0), displaySize, IM_COL32(0, 0, 0, 200));
        const char* msg = "GAME OVER";
        const float fontScale = 10.0f;
        float fontSize = ImGui::GetFontSize() * fontScale;
        ImFont* font = ImGui::GetFont();
        ImVec2 textSize = ImGui::CalcTextSize(msg);
        textSize.x *= fontScale;
        textSize.y *= fontScale;
        ImVec2 pos((displaySize.x - textSize.x) * 0.5f, (displaySize.y - textSize.y) * 0.5f);
        bg_drawlist->AddText(font, fontSize, pos, IM_COL32(255, 255, 255, 255), msg);
    }
    else if(m_status == GAME_WIN)
    {
        ImVec2 displaySize = ImGui::GetIO().DisplaySize;
        bg_drawlist->AddRectFilled(ImVec2(0, 0), displaySize, IM_COL32(0, 0, 0, 200));
        const char* msg = "WiN GAME";
        const float fontScale = 10.0f;
        float fontSize = ImGui::GetFontSize() * fontScale;
        ImFont* font = ImGui::GetFont();
        ImVec2 textSize = ImGui::CalcTextSize(msg);
        textSize.x *= fontScale;
        textSize.y *= fontScale;
        ImVec2 pos((displaySize.x - textSize.x) * 0.5f, (displaySize.y - textSize.y) * 0.5f);
        bg_drawlist->AddText(font, fontSize, pos, IM_COL32(255, 255, 255, 255), msg);
    }
    else
    {
        // update settings window
        {
            ImGui::Begin("Arkanoid");

            ImGui::Spacing();
            ImGui::SliderInt("Bricks columns", &m_settings.bricks_columns_count, Constants::ArkanoidSettings::bricks_columns_min, Constants::ArkanoidSettings::bricks_columns_max);
            ImGui::SliderInt("Bricks rows", &m_settings.bricks_rows_count, Constants::ArkanoidSettings::bricks_rows_min, Constants::ArkanoidSettings::bricks_rows_max);

            ImGui::SliderFloat("Bricks padding columns", &m_settings.bricks_columns_padding, Constants::ArkanoidSettings::bricks_columns_padding_min, Constants::ArkanoidSettings::bricks_columns_padding_max);
            ImGui::SliderFloat("Bricks padding rows", &m_settings.bricks_rows_padding, Constants::ArkanoidSettings::bricks_rows_padding_min, Constants::ArkanoidSettings::bricks_rows_padding_max);

            ImGui::Spacing();
            ImGui::SliderFloat("Ball radius", &m_settings.ball_radius, Constants::ArkanoidSettings::ball_radius_min, Constants::ArkanoidSettings::ball_radius_max);
            ImGui::SliderFloat("Ball speed", &m_settings.ball_speed, Constants::ArkanoidSettings::ball_speed_min, Constants::ArkanoidSettings::ball_speed_max);

            ImGui::Spacing();
            ImGui::SliderFloat("Carriage width", &m_settings.carriage_width, Constants::ArkanoidSettings::carriage_width_min, m_settings.world_size.x);

            ImGui::SliderInt("Levels count", &m_settings.levels_count, Constants::ArkanoidSettings::levels_min_count, Constants::ArkanoidSettings::levels_max_count);

            if (ImGui::Button("Reset"))
                resetGame();

            ImGui::End();
        }

        ImGuiIO& io = ImGui::GetIO();
        ImVec2 world_to_screen = { io.DisplaySize.x / Constants::ArkanoidSettings::world_size.x, io.DisplaySize.y / Constants::ArkanoidSettings::world_size.y };
        
        float alpha = static_cast<float>(m_accumulatorTime / m_fixedTimeStep);
        if (alpha < 0.0f)
        {
            alpha = 0.0f;
        }
        if (alpha > 1.0f)
        {
            alpha = 1.0f;
        }
        for(std::size_t i = 0; i < m_entityManager.getAll().size(); i++)
        {
            m_entityManager.getAll()[i]->render(*bg_drawlist, world_to_screen, alpha);
        }

        // Показываем сообщение в состоянии READY
        if (m_status == READY)
        {
            ImVec2 displaySize = ImGui::GetIO().DisplaySize;
            const char* msg = "Press Enter to Start";
            const float fontScale = 2.0f;
            float fontSize = ImGui::GetFontSize() * fontScale;
            ImFont* font = ImGui::GetFont();
            ImVec2 textSize = ImGui::CalcTextSize(msg);
            textSize.x *= fontScale;
            textSize.y *= fontScale;
            ImVec2 pos((displaySize.x - textSize.x) * 0.5f, displaySize.y * 0.7f);
            bg_drawlist->AddText(font, fontSize, pos, IM_COL32(255, 255, 255, 255), msg);
        }

        //  Render lifes
        float displayW = ImGui::GetIO().DisplaySize.x;
        float y = 10.0f;
        float x = 0.0f;
        for(int i = 0; i < m_lifes; i++)
        {
            x = displayW - 10 - (i+1)*24;
            bg_drawlist->AddCircleFilled(ImVec2(x, y), 5.0, IM_COL32(255, 0, 0, 255));
        }
    }

    // Rendering
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}


void Arkanoid_Impl::resetGame()
{
    clearEntities();
    m_levelManager.createRandomLevels(m_settings.levels_count, m_settings);
    printf("Total levels %zu\n", m_levelManager.getTotalLevels());
    LevelData level = m_levelManager.getCurrentLevel();
    createGameEntyties(m_entityManager, level);
    m_entityManager.sync();

    m_lifes = 5;
    m_status = READY;
    m_running = true;
}


void Arkanoid_Impl::loadCurrentLevel() {
    LevelData level = m_levelManager.getCurrentLevel();
    level.settings = m_settings;
    createGameEntyties(m_entityManager, level);
    m_entityManager.sync();
}


void Arkanoid_Impl::checkLevelComplete() {
    // Проверяем, остались ли разрушаемые кирпичи
    int breakableBricks = 0;
    for (auto* obj : m_entityManager.getAll()) {
        if (obj->getObjectType() == gameObjectType::brick) {
            IBrick* brick = static_cast<IBrick*>(obj);
            if (obj->isAlive() && brick->isBreakable()) {
                breakableBricks++;
            }
        }
    }
    
    if (breakableBricks == 0) {
        if (m_levelManager.nextLevel()) {
            clearEntities();
            loadCurrentLevel();
            m_status = READY;
        } else
        {
            m_status = GAME_WIN;
        }
    }
}


// handleCollision = handleContacts + handleSensors
void Arkanoid_Impl::handleCollision()
{
    Physics::stepSimulation();
    b2ContactEvents contactEvents;
    
    contactEvents = Physics::contactEvents();
    if(contactEvents.beginCount != 0) {
        for (int i = 0; i < contactEvents.beginCount; i++)
        {
            b2ContactBeginTouchEvent* event = contactEvents.beginEvents + i;

            void* userA = b2Shape_GetUserData(event->shapeIdA);
            void* userB = b2Shape_GetUserData(event->shapeIdB);

            if (!userA || !userB) continue;

            // Сначала обрабатываем смертельный сегмент
            if (userA == DEATH_SEGMENT_USERDATA || userB == DEATH_SEGMENT_USERDATA)
            {
                gameObject* other = (userA == DEATH_SEGMENT_USERDATA) ? static_cast<gameObject*>(userB) : static_cast<gameObject*>(userA);
                if (other && other->getObjectType() == gameObjectType::ball)
                {
                    Ball* ball = static_cast<Ball*>(other);
                    ball->markAsDead();
                    markObjectForRemoval(ball);
                }
                continue;       // UB if not use continue; operator
            }

            if (userA == BORDERS_SEGMENT_USERDATA || userB == BORDERS_SEGMENT_USERDATA)
            {
                Audio::enqueueSound(SoundId::BallHit);
                continue;       // UB if not use continue; operator
            }

            gameObject* objA = (gameObject*)userA;
            gameObject* objB = (gameObject*)userB;
            gameObjectType typeA = objA->getObjectType();
            gameObjectType typeB = objB->getObjectType();

            // ball + brick
            if ((typeA == gameObjectType::ball && typeB == gameObjectType::brick) ||
                (typeB == gameObjectType::ball && typeA == gameObjectType::brick))
            {
                IBrick* brick = (typeA == gameObjectType::brick) ? static_cast<IBrick*>(objA) : static_cast<IBrick*>(objB);

                if (!brick->isBreakable())
                {
                    Ball* ball = (typeA == gameObjectType::ball) ? static_cast<Ball*>(objA) : static_cast<Ball*>(objB);
                    // Меняем угол на 1-2 градуса
                    float angle = 0.02f * ((rand()%100) / 100.0f - 0.5f);
                    // Матрица поворота или просто малый импульс в бок
                    b2Body_ApplyLinearImpulseToCenter(ball->getBodyId(), {angle, 0.0f}, true);
                }

                brick->takeDamage(25);
            }

            // ball + carriage
            if ((typeA == gameObjectType::ball && typeB == gameObjectType::carriage) ||
                (typeB == gameObjectType::ball && typeA == gameObjectType::carriage))
            {
                Carriage* carriage = (typeA == gameObjectType::carriage) ? static_cast<Carriage*>(objA) : static_cast<Carriage*>(objB);
                Ball* ball = (typeA == gameObjectType::ball) ? static_cast<Ball*>(objA) : static_cast<Ball*>(objB);
                carriage->faceBall(*ball);
            }
        }
    }
}


void Arkanoid_Impl::handleSensors()
{
    // необходимо сделать двухпроходной цикл чтобы не изменить формы или тела во время обработки сенсоров,
    // а сделать это только после.
    b2SensorEvents sensorEvents = b2World_GetSensorEvents(Physics::getWorld());
    if(sensorEvents.beginCount == 0)
    {
        return;
    }

    for (int i = 0; i < sensorEvents.beginCount; ++i)
    {
        b2SensorBeginTouchEvent* beginTouch = sensorEvents.beginEvents + i;

        gameObject* sensor = static_cast<gameObject*>(b2Shape_GetUserData(beginTouch->sensorShapeId));
        gameObject* visitor = static_cast<gameObject*>(b2Shape_GetUserData(beginTouch->visitorShapeId));
        
        if(sensor == nullptr || visitor == nullptr)
            continue;

        gameObjectType typeSensor = sensor->getObjectType();
        gameObjectType typeVisitor = visitor->getObjectType();
        
        if(typeSensor != gameObjectType::bonus)
            continue;
        else if(typeSensor == gameObjectType::bonus && typeVisitor == gameObjectType::carriage)
        {
            m_caughtedBonusesPerFrame.push_back(static_cast<Bonus*>(sensor));
        }
    }

    Carriage* carriage = m_entityManager.findCarriage();
    if(carriage == nullptr)     //  Это вроде невозможно, т.к. на протяжении всей игры каретка должна присутствовать
    {
        return;
    }
    
    for(size_t i = 0; i < m_caughtedBonusesPerFrame.size(); i++)
    {
        gameBonusType bonusType = m_caughtedBonusesPerFrame[i]->getBonusType();

        if(bonusType == gameBonusType::widthCarriage) 
        {
            printf("Catch carriage WIDTH bonus.\n");
            carriage->applyBonus(bonusType);
            m_caughtedBonusesPerFrame[i]->markAsDead();
        }
        else if(bonusType == gameBonusType::addBalls) 
        {
            printf("Catch carriage BALLS bonus.\n");
            carriage->applyBonus(bonusType);
            m_caughtedBonusesPerFrame[i]->markAsDead();
        }
        else if(bonusType == gameBonusType::extraLife)
        {
            printf("Catch carriage EXTRA LIFE bonus.\n");
            m_caughtedBonusesPerFrame[i]->markAsDead();
            if(m_lifes <= maxLifes - 1)
            {
                m_lifes++;
                Audio::enqueueSound(SoundId::ExtraLife);
            }
        }
    }
    m_caughtedBonusesPerFrame.clear();
}


void Arkanoid_Impl::addEntity(gameObject* obj)
{
    m_entityManager.add(obj);
}


void Arkanoid_Impl::updateEntities()
{
    for(gameObject* obj : m_entityManager.getAll())
    {
        obj->update(this);
    }
}


void Arkanoid_Impl::clearEntities()
{
    m_entityManager.clear();
}


void Arkanoid_Impl::markObjectForRemoval(gameObject* obj)
{
    m_entityManager.markForRemoval(obj);
}


void Arkanoid_Impl::checkFallenBalls()
{
    int ballsCount = 0;

    for (auto* obj : m_entityManager.getAll())
    {
        if (obj->getObjectType() == gameObjectType::ball)
            ++ballsCount;
    }
    
    if (ballsCount == 0)
    {
        m_lifes -= 1;
        if (m_lifes > 0)
        {
            m_status = READY;
            spawnBall();
        }
        else
        {
            m_status = GAME_OVER;
            m_running = false;
        }
    }
}


void Arkanoid_Impl::spawnBall()     //  Make m_entityManager method?
{
    printf("Spawn Ball\n");
    Carriage* carriage = m_entityManager.findCarriage();
    if(!carriage)
    {
        printf("Can't find a carriage.\n");
        return;
    }
    float ballR = m_settings.ball_radius;
    b2Vec2 carriagePosition = carriage->getPosition();
    b2Vec2 newBallPosition  = {carriagePosition.x, carriagePosition.y - ballR * 3.0f};
    Ball *startBall = new Ball(newBallPosition, ballR, {0.0f, 0.0f});
    m_entityManager.add(startBall);
    m_entityManager.sync();
}


void Arkanoid_Impl::startBall()     //  Make ball method?
{
    Ball* ball = m_entityManager.findBall();
    ball->setVelocity({ 0.0f, -m_settings.ball_speed });
}