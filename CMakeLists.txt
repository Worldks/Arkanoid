cmake_minimum_required(VERSION 3.16 FATAL_ERROR)

set(PROJECT_NAME arkanoid)
project(${PROJECT_NAME})

set(CMAKE_CXX_STANDARD 20)			# Для Box2d под Windows
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

add_executable(${PROJECT_NAME} 
#    src/Core/*
    src/Core/game.cpp
    src/Core/Physics.cpp
    src/Core/levelInit.cpp
    src/Core/audio.cpp
    src/Core/levelManager.cpp
    src/Entities/ball.cpp
    src/Entities/bonus.cpp
    src/Entities/ballsBrick.cpp
    src/Entities/breakableBrick.cpp
    src/Entities/unbreakableBrick.cpp
    src/Entities/bonusBrick.cpp
    src/Entities/carriage.cpp
    src/States/arkanoid_impl.cpp
    src/States/mainMenu.cpp
    src/States/pauseGame.cpp
    src/Entities/entityManager.cpp
    src/main.cpp
)

# Установка флагов для конкретной цели (target)
# Установка флагов в зависимости от компилятора
if(MSVC)
    add_compile_definitions(_USE_MATH_DEFINES) # Чтобы использовать  математические константы типо M_PI из <cmath>
    target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<CONFIG:Debug>:/W4 /Od> # /W4 - высокий уровень предупреждений, /Od - отключить оптимизацию
    )
else()
    target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<CONFIG:Debug>:-Og -Wall -Wextra>
    )
endif()

set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "Disable Wayland support")
add_subdirectory(include/glfw)
target_link_libraries(${PROJECT_NAME} glfw)

add_subdirectory(include/glad)
target_link_libraries(${PROJECT_NAME} glad)

add_subdirectory(include/box2d)
target_link_libraries(${PROJECT_NAME} box2d)

set(IMGUI_INCLUDE
    include/imgui/imgui.h
    include/imgui/backends/imgui_impl_glfw.h
    include/imgui/backends/imgui_impl_opengl3.h
)

set(IMGUI_SOURCES
    include/imgui/imgui.cpp
    include/imgui/backends/imgui_impl_glfw.cpp
    include/imgui/backends/imgui_impl_opengl3.cpp
    include/imgui/imgui_demo.cpp
    include/imgui/imgui_draw.cpp
    include/imgui/imgui_tables.cpp
    include/imgui/imgui_widgets.cpp
)

add_library(ImGui STATIC 
    ${IMGUI_SOURCES}
    ${IMGUI_INCLUDE}
)

target_include_directories(ImGui PUBLIC include)
target_include_directories(ImGui PUBLIC include/imgui)  # whithout this not build imgui_impl_glfw.cpp:99:10
target_link_libraries(ImGui PRIVATE glad glfw)

target_link_libraries(${PROJECT_NAME} ImGui)

target_include_directories(${PROJECT_NAME} PUBLIC src)
if(UNIX AND NOT APPLE)
    target_link_libraries(${PROJECT_NAME} 
        pthread
        m
        dl # Link to -ldl if you get errors about dlopen()
        #atomic # Link to -latomic if you get errors about __atomic_load_8, etc.
    )
endif()
