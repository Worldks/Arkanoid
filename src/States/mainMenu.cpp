#include "mainMenu.h"
#include "arkanoid_impl.h"
#include "../Core/game.h"


#include <cstdlib>


#include <imgui/imgui.h>
#include <imgui/imgui_internal.h>
#include <imgui/backends/imgui_impl_glfw.h>
#include <imgui/backends/imgui_impl_opengl3.h>


void MainMenu::handleInput()
{
    if(ImGui::IsKeyPressed(ImGuiKey_Escape, false))
    {
        exit(0);
    }
}


void MainMenu::draw()
{
    ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f, ImGui::GetIO().DisplaySize.y * 0.5f), 
                            ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    
    ImGui::Begin("Main Menu", nullptr, 
        ImGuiWindowFlags_NoDecoration | 
        ImGuiWindowFlags_AlwaysAutoResize | 
        ImGuiWindowFlags_NoBackground);

    ImGui::SetWindowFontScale(2.0f);

    if (ImGui::Button("START GAME", ImVec2(200, 60))) {
        // Сброс уровней и переход в игру
        Game& game = Game::getInstance();
        Arkanoid_Impl* arkanoid = dynamic_cast<Arkanoid_Impl*>(game.getState("Arkanoid"));
        if (arkanoid)
        {
            arkanoid->resetGame();
        }
        game.setCurrentState("Arkanoid");
    }

    ImGui::Spacing();
    if (ImGui::Button("EXIT", ImVec2(200, 60))) {
        exit(0);
    }
    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}