#ifndef LEVELDATA_H_SENTRY
#define LEVELDATA_H_SENTRY

#include "../Entities/gameObject.h"
#include "constants.h"
#include <vector>

// Тип кирпича в уровне
enum class BrickType {
    None,              // Пустая клетка
    Breakable,         // Обычный разрушаемый
    Unbreakable,       // Неразрушаемый
    BallsBrick,        // Кирпич с шарами
    BonusWidth,        // Бонус: ширина каретки
    BonusBalls,        // Бонус: дополнительные шары
    BonusLife          // Бонус: дополнительная жизнь
};


// Данные одного кирпича в сетке уровня
struct BrickCell {
    BrickType type = BrickType::None;
    int health = 100;              // для Breakable/BallsBrick/Bonus
    int numberOfBalls = 3;         // для BallsBrick
    gameBonusType bonusType;       // для BonusBrick
};

// Описание одного уровня
struct LevelData {
    int levelNumber;
    int rows;
    int cols;
    std::vector<std::vector<BrickCell>> grid;  // grid[row][col]
    
    // Настройки уровня (можно переопределить базовые)
    Constants::ArkanoidSettings settings;
    
    LevelData(int num, int r, int c) 
        : levelNumber(num), rows(r), cols(c)
        , grid(r, std::vector<BrickCell>(c))
    {}
};

#endif