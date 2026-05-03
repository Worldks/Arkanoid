#include "pauseGame.h"
#include "../Core/game.h"


#include <imgui/imgui.h>
#include <imgui/imgui_internal.h>
#include <imgui/backends/imgui_impl_glfw.h>
#include <imgui/backends/imgui_impl_opengl3.h>


void PauseGame::draw()
{
    ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f, ImGui::GetIO().DisplaySize.y * 0.5f), 
                            ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    
    ImGui::Begin("Pause Game", nullptr, 
        ImGuiWindowFlags_NoDecoration | 
        ImGuiWindowFlags_AlwaysAutoResize | 
        ImGuiWindowFlags_NoBackground);

    ImGui::SetWindowFontScale(2.0f);

    if (ImGui::Button("RESUME GAME", ImVec2(200, 60))) {
        Game::getInstance().setCurrentState("Arkanoid");
    }

    if (ImGui::Button("MAIN MENU", ImVec2(200, 60))) {
        Game::getInstance().setCurrentState("MainMenu");
    }
    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}