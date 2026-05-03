#include "game.h"
#include "../States/state.h"
#include "audio.h"
#include "constants.h"


#include <imgui/imgui.h>
#include <imgui/imgui_internal.h>
#include <imgui/backends/imgui_impl_glfw.h>
#include <imgui/backends/imgui_impl_opengl3.h>


Game& Game::getInstance()
{
    static Game self;
    return self;
}


Game::Game()
    : m_window(nullptr)
    , m_currentTime(0.0f)
    , m_previousCurrentTime(0.0f)
    , m_currentState(nullptr)
{
}


Game::~Game()
{
}


static void glfw_error_callback(int error, const char *description)
{
    fprintf(stderr, "Glfw error %d: %s\n", error, description);
}


static int init_libs(GLFWwindow** window)
{
    glfwSetErrorCallback(glfw_error_callback);
    /* Initialize the library */
    if (!glfwInit())
        return -1;

    /* Create a windowed mode window and its OpenGL context */
    *window = glfwCreateWindow(1920, 1080, "ARKANOID", NULL, NULL);
    if (!(*window))
    {
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(*window);

    if(!gladLoadGL())
    {
        fprintf(stderr, "Can't load GLAD\n");
        return -1;
    }

    //glfwSetKeyCallback(*window, key_callback);
    printf("OpenGL %d.%d\n", GLVersion.major, GLVersion.minor);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplOpenGL3_Init();
    ImGui_ImplGlfw_InitForOpenGL(*window, true);

    if(Audio::init() != 0)
        return -1;
    
    return 0;
}

int Game::init()
{
    int exit = init_libs(&m_window);
    if(exit == -1)
        return -1;

    /*  check resources*/

    bool checkMusic = Audio::isFileMusicExist("../resources/musics/background/Tyomnyj_vajb.mp3");
    if(!checkMusic)
    {
        printf("File music dont exist.\n");
        return -1;
    }

    // Чтобы кнопки нажимались стрелками
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    io.DisplaySize.x = Constants::ArkanoidSettings::world_size.x;
    io.DisplaySize.y = Constants::ArkanoidSettings::world_size.y;
    glfwSetWindowSize(m_window, static_cast<int>(ImGui::GetIO().DisplaySize.x), static_cast<int>(ImGui::GetIO().DisplaySize.y));
    glfwSwapInterval(1);
    glfwSetWindowAspectRatio(m_window, 4, 3);

    Audio::playMusic("../resources/musics/background/Tyomnyj_vajb.mp3"); 

    return 0;
}


void Game::run()
{
    int fb_w, fb_h;
    m_currentTime = glfwGetTime();
    while (!glfwWindowShouldClose(m_window)) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        m_previousCurrentTime = m_currentTime;
        m_currentTime = glfwGetTime();
        double elapsedTime = m_currentTime - m_previousCurrentTime;
        if(elapsedTime > 0.020)
            printf("Elapsed time = %lf\n", elapsedTime);

        if (m_currentState) {
            m_currentState->handleInput();
            m_currentState->update(elapsedTime);
            Audio::update();
            
            glfwGetFramebufferSize(m_window, &fb_w, &fb_h);
            glViewport(0, 0, fb_w, fb_h);

            m_currentState->draw();
        }

        glfwSwapBuffers(m_window);
        glfwPollEvents();
    }
}


State* Game::getState(const std::string& name)
{
    auto it = m_states.find(name);
    if (it == m_states.end())
        return nullptr;
    return it->second.get();
}


void Game::addState(const std::string& id, State* state)
{
    m_states.emplace(id, std::unique_ptr<State>(state));
}


void Game::setCurrentState(const std::string& name)
{
    State* previous = m_currentState;
    m_currentState = m_states.at(name).get();
    m_currentState->setPrevious(previous);
}