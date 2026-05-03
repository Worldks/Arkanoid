#ifndef PAUSEGAME_H_SENTRTY
#define PAUSEGAME_H_SENTRTY


#include "state.h"


class PauseGame: public State
{
public:
    PauseGame() {};

    void update(double /*elapsedTime*/) override {}
    void handleInput() override {};
    void draw() override;
};


#endif