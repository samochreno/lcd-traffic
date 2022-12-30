#include "Game/Player.hpp"

#include <Arduino.h>

#include "Scene.hpp"s
#include "Vec2.hpp"
#include "Collidable.hpp"
#include "Constant.hpp"
#include "Input.hpp"
#include "Maths.hpp"
#include "Application.hpp"

namespace Traffic::Game
{
    namespace Offset
    {
        namespace X
        {
            static constexpr int8_t Min = -9;
            static constexpr int8_t Max = 9;
        }

        namespace Y
        {
            static constexpr int8_t Min = -1;
            static constexpr int8_t Max = 2;
        }
    }

    Player::Player()
        : m_Position{ 0.0f, -0.5f }, m_PositionOffset{ Offset::X::Min, Offset::Y::Min }
    {
    }

    auto Player::OnUpdate(Scene& t_scene) -> void
    {
        m_Position.X += Constant::Speed::Car * t_scene.GetDeltaTime();
        t_scene.GetCamera().SetPosition({ m_Position.X, 0 });

        if (Input::OnDown::Up())
        {
            m_PositionOffset.Y += 1;
        }

        if (Input::OnDown::Down())
        {
            m_PositionOffset.Y -= 1;
        }

        if (Input::OnDown::Left())
        {
            m_PositionOffset.X -= 1;
        }

        if (Input::OnDown::Right()) 
        {
            m_PositionOffset.X += 1;
        }

        m_PositionOffset.X = Math::Clamp(m_PositionOffset.X, Offset::X::Min, Offset::X::Max);
        m_PositionOffset.Y = Math::Clamp(m_PositionOffset.Y, Offset::Y::Min, Offset::Y::Max);
    }

    auto Player::GetVisualPosition() const -> Vec2<float>
    {
        return Vec2<float>{ m_Position.X + m_PositionOffset.X, m_Position.Y + m_PositionOffset.Y };
    }

    auto Player::GetVisualDrawOrder() const -> uint8_t
    {
        return Constant::DrawOrder::Vehicle;
    }

    auto Player::GetVisualString() const -> StringRef
    {
        return { "\x01\x02", 2 };
    }

    auto Player::OnCollidedWith(ICollidable *const t_collidable) -> void
    {
        if (t_collidable->GetPhysicsLayer() == Constant::PhysicsLayer::Enemy)
        {
            Application::SwitchToScene::GameOver();
        }
    }

    auto Player::GetPhysicsLayer() const -> uint8_t
    {
        return Constant::PhysicsLayer::Player;
    }
}