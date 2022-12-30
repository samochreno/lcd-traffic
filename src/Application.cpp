#include "Application.hpp"

#include "Camera.hpp"
#include "Physics.hpp"
#include "Scene.hpp"
#include "Input.hpp"

#include "Game/Player.hpp"
#include "Game/Road.hpp"
#include "Game/RoadSpaceManager.hpp"

namespace Traffic
{
    static Scene CurrentScene;

    auto Application::Start() -> void
    {
        Camera::Start();
        Input::Start();
        SwitchToScene::Game();
    }

    auto Application::Update() -> void
    {
        Input::Update();
        CurrentScene.Update();
        Physics::Update();
    }

    auto Application::SwitchToScene::Menu() -> void
    {
        CurrentScene.Reset();
    }

    auto Application::SwitchToScene::Game() -> void
    {
        CurrentScene.Reset();

        auto* const player = new Game::Player();
        CurrentScene.AddComponent(player);
        CurrentScene.AddRenderable(player);
        CurrentScene.AddCollidable(player);

        constexpr float baseY = 0.0f - Camera::Resolution::Y / 2.0f + 0.5f;
        for (size_t i = 0; i < Camera::Resolution::Y; i++)
        {
            auto* const road = new Game::Road(baseY + i);
            CurrentScene.AddComponent(road);
            CurrentScene.AddRenderable(road);
        }

        auto* const roadSpaceManager = new Game::RoadSpaceManager(CurrentScene);
        CurrentScene.AddComponent(roadSpaceManager);
    }

    auto Application::SwitchToScene::GameOver() -> void
    {
        CurrentScene.Reset();
    }
}
