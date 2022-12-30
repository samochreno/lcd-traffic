#include "Game/Road.hpp"

#include <Arduino.h>

#include "Scene.hpp"
#include "Vec2.hpp"
#include "Renderable.hpp"
#include "Constant.hpp"

namespace Traffic::Game
{
    Road::Road(const float& t_positionY)
        : m_Position{ 0, t_positionY }
    {
    }

    auto Road::OnUpdateLate(Scene& t_scene) -> void
    {
        m_Position.X = t_scene.GetCamera().GetPosition().X;
    }

    auto Road::GetVisualPosition() const -> Vec2<float>
    {
        return m_Position;
    }

    auto Road::GetVisualString() const -> StringRef
    {
        return StringRef
        {
            "\x00\x00\x00\x00\x00"
            "\x00\x00\x00\x00\x00"
            "\x00\x00\x00\x00\x00"
            "\x00\x00\x00\x00\x00"
            "\x00\x00",
            22
        };
    }

    auto Road::GetVisualDrawOrder() const -> uint8_t
    {
        return Constant::DrawOrder::Road;
    }
}