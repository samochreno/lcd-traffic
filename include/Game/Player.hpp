#ifndef TRAFFIC_GAME_PLAYER_HPP
#define TRAFFIC_GAME_PLAYER_HPP

#include <Arduino.h>

#include "Component.hpp"
#include "Renderable.hpp"
#include "Collidable.hpp"
#include "Vec2.hpp"

namespace Traffic::Game
{
    class Player : public virtual IComponent, public virtual IRenderable, public virtual ICollidable
    {
    public:
        Player();
        virtual ~Player() = default;

        auto OnUpdate(Scene& t_scene) -> void override;

        auto GetVisualPosition() const -> Vec2<float> override;  
        auto GetVisualString() const -> StringRef override;  
        auto GetVisualDrawOrder() const -> uint8_t override;  

        auto OnCollidedWith(ICollidable* const t_collidable) -> void override;
        auto GetPhysicsLayer() const -> uint8_t override;

    private:
        Vec2<float> m_Position{};
        Vec2<int8_t> m_PositionOffset{};
    };
}

#endif
