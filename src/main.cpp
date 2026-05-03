#include "Core/game.h"
#include "States/mainMenu.h"
#include "States/arkanoid_impl.h"
#include "States/pauseGame.h"


int main(int /*argc*/, char** /*argv*/)
{
    Game& game = Game::getInstance();
    if(game.init() != 0)
        return 1;

    game.addState("MainMenu", new MainMenu);
    game.addState("Arkanoid", new Arkanoid_Impl);
    game.addState("PauseGame", new PauseGame);

    game.setCurrentState("MainMenu");
    game.run();
    return 0;
}