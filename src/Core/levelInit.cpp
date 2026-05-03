#include "levelInit.h"
#include "../Entities/brick.h"
#include "../Entities/entityManager.h"

#include <random>
#include <chrono>

void createGameEntyties(EntityManager& entityManager, const LevelData& levelData)
{
    const auto& settings = levelData.settings;
    float carriageHalfW = settings.carriage_width * 0.5f;
    Carriage *carriage = new Carriage({400.0f, 550.0f}, {carriageHalfW, 5.5f}, 600.0f);
    b2Vec2 carriagePosition = carriage->getPosition();
    float ballR = settings.ball_radius;
    b2Vec2 ballStartPosition = {carriagePosition.x, carriagePosition.y - ballR * 3.0f};
    Ball *startBall = new Ball(ballStartPosition, ballR, {0.0f, 0.0f});
    entityManager.add(carriage);
    entityManager.add(startBall);
    
    float bricks_width = (Constants::ArkanoidSettings::world_size.x - 
                         (levelData.cols - 1) * settings.bricks_columns_padding) / 
                         (float)levelData.cols;
    float bricks_height = 24.0f;
    
    // Создаём кирпичи из сетки уровня
    for (int i = 0; i < levelData.rows; i++) {
        for (int j = 0; j < levelData.cols; j++) {
            const BrickCell& cell = levelData.grid[i][j];
            
            if (cell.type == BrickType::None)
                continue;
            
            b2Vec2 position = b2Vec2{
                j * (bricks_width + settings.bricks_columns_padding),
                i * (bricks_height + settings.bricks_rows_padding)
            };
            position.x += bricks_width / 2.0f;
            position.y += bricks_height / 2.0f;
            b2Vec2 halfSize = b2Vec2{bricks_width / 2.0f, bricks_height / 2.0f};
            
            // Создаём нужный тип кирпича
            switch (cell.type) {
                case BrickType::Breakable:
                    entityManager.add(new BreakableBrick(
                        position, halfSize, 
                        Constants::gameObjectColors::breakableBrick, 
                        static_cast<float>(cell.health)
                    ));
                    break;
                    
                case BrickType::Unbreakable:
                    entityManager.add(new UnbreakableBrick(position, halfSize));
                    break;
                    
                case BrickType::BallsBrick:
                    entityManager.add(new BallsBrick(
                        position, halfSize, 
                        static_cast<float>(cell.health),
                        cell.numberOfBalls
                    ));
                    break;
                    
                case BrickType::BonusWidth:
                    entityManager.add(new BonusBrick(
                        position, halfSize, 
                        static_cast<float>(cell.health),
                        gameBonusType::widthCarriage
                    ));
                    break;
                    
                case BrickType::BonusBalls:
                    entityManager.add(new BonusBrick(
                        position, halfSize, 
                        static_cast<float>(cell.health),
                        gameBonusType::addBalls
                    ));
                    break;
                    
                case BrickType::BonusLife:
                    entityManager.add(new BonusBrick(
                        position, halfSize, 
                        static_cast<float>(cell.health),
                        gameBonusType::extraLife
                    ));
                    break;
                    
                default:
                    break;
            }
        }
    }
}


LevelData generateRandomLevel(const Constants::ArkanoidSettings& settings)
{
    int rows = settings.bricks_rows_count;
    int cols = settings.bricks_columns_count;
    LevelData level(1, rows, cols);
    level.settings = settings;

    unsigned seed = static_cast<unsigned>(
        std::chrono::steady_clock::now().time_since_epoch().count());
    std::mt19937 rng(seed);

    //  Breakable   50%
    //  None        10%
    //  Unbreakable 10%
    //  BallsBrick   8%
    //  BonusWidth   8%
    //  BonusBalls   7%
    //  BonusLife    7%
    std::discrete_distribution<int> dist({50, 10, 10, 8, 8, 7, 7});

    const BrickType typeTable[] = {
        BrickType::Breakable,
        BrickType::None,
        BrickType::Unbreakable,
        BrickType::BallsBrick,
        BrickType::BonusWidth,
        BrickType::BonusBalls,
        BrickType::BonusLife,
    };

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            BrickCell& cell = level.grid[i][j];
            cell.type = typeTable[dist(rng)];

            switch (cell.type)
            {
                case BrickType::Breakable:
                    cell.health = 100;
                    break;
                case BrickType::BallsBrick:
                    cell.health = 100;
                    cell.numberOfBalls = 3;
                    break;
                case BrickType::BonusWidth:
                    cell.health = 100;
                    cell.bonusType = gameBonusType::widthCarriage;
                    break;
                case BrickType::BonusBalls:
                    cell.health = 100;
                    cell.bonusType = gameBonusType::addBalls;
                    break;
                case BrickType::BonusLife:
                    cell.health = 100;
                    cell.bonusType = gameBonusType::extraLife;
                    break;
                default:
                    break;
            }
        }
    }

    return level;
}