#ifndef CONSTANTS_H_SENTRY
#define CONSTANTS_H_SENTRY


#include <box2d/math_functions.h>
#include <imgui/imgui.h>


#include "../Entities/gameObject.h"


namespace CollisionCategories {
    constexpr uint64_t Default  = 1u;  // стены, блоки, каретка
    constexpr uint64_t Ball     = 2u;
    constexpr uint64_t Bonus    = 4u;
    constexpr uint64_t Carriage = 8u;
    
    constexpr uint64_t DefaultMask = Default | Ball;
    constexpr uint64_t CarriageMask = DefaultMask | Bonus;
}


namespace Constants{

    inline constexpr float m_physicsFactorPtoM = 0.04f;    //  1 meter - 25 px
    inline constexpr float m_physicsFactorMtoP = 25.0f;

    struct ArkanoidSettings
    {
        static constexpr int bricks_columns_min = 10;
        static constexpr int bricks_columns_max = 30;
        static constexpr int bricks_rows_min = 3;
        static constexpr int bricks_rows_max = 10;

        static constexpr float bricks_columns_padding_min = 5.0f;
        static constexpr float bricks_columns_padding_max = 20.0f;
        static constexpr float bricks_rows_padding_min = 5.0f;
        static constexpr float bricks_rows_padding_max = 20.0f;

        static constexpr float ball_radius_min = 5.0f;
        static constexpr float ball_radius_max = 50.0f;
        static constexpr float ball_speed_min = 1.0f;
        static constexpr float ball_speed_max = 5000.0f;

        static constexpr float carriage_width_min = 50.0f;

        static constexpr b2Vec2 world_size = {800.0f, 600.f};

        int bricks_columns_count = 15;
        int bricks_rows_count = 7;

        float bricks_columns_padding = 5.0f;
        float bricks_rows_padding = 5.0f;

        float ball_radius = 10.0f;
        float ball_speed = 150.0f;

        float carriage_width = 100.0f;

        int levels_count = 2;
        static constexpr int levels_min_count = 1;
        static constexpr int levels_max_count = 10;
    };


    struct gameObjectColors {
        static inline const ImColor unbreakableBrick    {0.5f, 0.5f, 0.5f};
        static inline const ImColor breakableBrick      {0.6f, 0.2f, 0.8f};
        static inline const ImColor ballsBrick          {0.3f, 0.5f, 0.2f};
        static inline const ImColor bonusBrick          {0.3f, 0.6f, 0.9f};
        static inline const ImColor balls               {0.3f, 0.5f, 0.2f};
        static inline const ImColor carriage            {1.0f, 1.0f, 1.0f};

        static ImColor getBonusColor(gameBonusType type) {
            switch(type) {
                case gameBonusType::widthCarriage: return carriage;
                case gameBonusType::extraLife:     return {1.0f, 0.2f, 0.2f};
                case gameBonusType::addBalls:      return balls;
            }
            return {0.1f, 0.1f, 0.1f};      // Error
        }
    };
}


#endif