#ifndef GAME_H_SENTRTY
#define GAME_H_SENTRTY

#include <string>
#include <map>
#include <memory>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "audio.h"
#include "Physics.h"


class State;


class Game
{
public:

    static Game& getInstance();

    /**
     * Init application and set application directory
     * @param command: argv[0]
     */
    int init();

    /**
     * Enter application main loop
     */
    void run();

    /**
     * Register a new game state
     */
    void addState(const std::string& name, State* state);

    /**
     * Set the next state to be displayed
     */
    void setCurrentState(const std::string& name);

    // Access a registered state by name (non-owning pointer).
    State* getState(const std::string& name);

private:
    Game();
    Game(const Game&);
    ~Game();


    GLFWwindow*         m_window;
    double              m_currentTime;
    double              m_previousCurrentTime;

    Physics m_physicsWorld;     //  Should delete, cause static class dont have an instacne?
    Audio m_audioSystem;        //  Should delete, cause static class dont have an instacne?

    // State management
    std::map<std::string, std::unique_ptr<State>> m_states;
    State* m_currentState;
};

#endif