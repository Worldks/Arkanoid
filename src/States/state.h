#ifndef STATE_H_SENTRTY
#define STATE_H_SENTRTY


#include <imgui/backends/imgui_impl_glfw.h>


/**
 * Abstract base class for game states
 */
class State
{
public:
    virtual ~State() = default;


    virtual void update(double elapsedTime) = 0;
    virtual void handleInput() = 0;
    virtual void draw() = 0;

    void setPrevious(State* state) { m_previous = state; }
    State* getPrevious() const { return m_previous; }

private:
    State* m_previous = nullptr;
};


#endif