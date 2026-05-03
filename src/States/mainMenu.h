#ifndef MAINMENU_H_SENTRTY
#define MAINMENU_H_SENTRTY


#include "state.h"


class MainMenu: public State
{
public:
    MainMenu() {};

    void update(double /*elapsedTime*/) override {}
    void handleInput() override;
    void draw() override;
};


#endif