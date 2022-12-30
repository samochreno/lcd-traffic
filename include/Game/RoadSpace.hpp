#ifndef TRAFFIC_GAME_ROADSPACE_HPP
#define TRAFFIC_GAME_ROADSPACE_HPP

#include <Arduino.h>

#include "Component.hpp"
#include "Renderable.hpp"
#include "Vec2.hpp"

namespace Traffic::Game
{
    class RoadSpace : public virtual IComponent, public virtual IRenderable
    {
    public:
        RoadSpace(const Vec2<float>& t_position);
        virtual ~RoadSpace() = default;

        auto SetPositionX(const float& t_value) -> void { m_Position.X = t_value; }

        auto GetVisualPosition() const -> Vec2<float> override;  
        auto GetVisualString() const -> StringRef override;  
        auto GetVisualDrawOrder() const -> uint8_t override;  

    private:
        Vec2<float> m_Position{};
    };
}

#endif
