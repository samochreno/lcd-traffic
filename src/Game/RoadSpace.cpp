#include "Game/RoadSpace.hpp"

#include <Arduino.h>

#include "Vec2.hpp"
#include "Constant.hpp"

namespace Traffic::Game
{
    RoadSpace::RoadSpace(const Vec2<float>& t_position)
        : m_Position{ t_position }
    {
    }

    auto RoadSpace::GetVisualString() const -> StringRef
    {
        return StringRef{ " ", 1 };
    }

    auto RoadSpace::GetVisualDrawOrder() const -> uint8_t
    {
        return Constant::DrawOrder::RoadSpace;
    }

    auto RoadSpace::GetVisualPosition() const -> Vec2<float>
    {
        return m_Position;
    }
}
