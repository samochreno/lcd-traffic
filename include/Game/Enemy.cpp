#include "Game/Enemy.hpp"

#include <Arduino.h>
#include <assert.h>

#include "Scene.hpp"
#include "Vec2.hpp"
#include "Collidable.hpp"
#include "Constant.hpp"
#include "Physics.hpp"

namespace Traffic::Game
{
    Enemy::Enemy(const Vec2<float>& t_position, const StringRef& t_visualPosition)
        : m_Position{ t_position }
    {
    }

    auto Enemy::OnUpdate(Scene &t_scene) -> void
    {
    }

    auto Enemy::GetVisualPosition() const -> Vec2<float>
    {
    }
    
    auto Enemy::GetVisualString() const -> StringRef
    {
    }

    auto Enemy::GetVisualDrawOrder() const -> uint8_t
    {
        return Constant::DrawOrder::Vehicle;
    }

    auto Enemy::OnCollidedWith(ICollidable *const t_collidable) -> void
    {
        assert(t_collidable->GetPhysicsLayer() == Constant::PhysicsLayer::Player);
    }

    auto Enemy::GetPhysicsLayer() const -> Physics::Layer
    {
        return Constant::PhysicsLayer::Enemy;
    }
}