#ifndef TRAFFIC_GAME_ENEMY_HPP
#define TRAFFIC_GAME_ENEMY_HPP

#include <Arduino.h>

#include "Component.hpp"
#include "Renderable.hpp"
#include "Collidable.hpp"
#include "Vec2.hpp"

namespace Traffic::Game
{
    class Enemy : public virtual IComponent, public virtual IRenderable, public virtual ICollidable
    {
    public:
        Enemy(const Vec2<float>& t_position, const StringRef& t_visualString);
        virtual ~Enemy() = default;

        auto OnUpdate(Scene& t_scene) -> void override;

        auto GetVisualPosition() const -> Vec2<float> override;  
        auto GetVisualString() const -> StringRef override;  
        auto GetVisualDrawOrder() const -> uint8_t override;  

        auto OnCollidedWith(ICollidable* const t_collidable) -> void override;
        auto GetPhysicsLayer() const -> uint8_t override;

    private:
        Vec2<float> m_Position{};
    };
}

#endif
