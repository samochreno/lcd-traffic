#ifndef TRAFFIC_GAME_ROAD_HPP
#define TRAFFIC_GAME_ROAD_HPP

#include <Arduino.h>

#include "Component.hpp"
#include "Renderable.hpp"
#include "Vec2.hpp"

namespace Traffic::Game
{
    class Road : public virtual IComponent, public virtual IRenderable
    {
    public:
        Road(const float& t_positionY);
        virtual ~Road() = default;

        auto OnUpdateLate(Scene& t_scene) -> void override;

        auto GetVisualPosition() const -> Vec2<float> override;  
        auto GetVisualString() const -> StringRef override;  
        auto GetVisualDrawOrder() const -> uint8_t override;  

    private:
        Vec2<float> m_Position{};
    };
}

#endif
