#ifndef TRAFFIC_COLLIDABLE_HPP
#define TRAFFIC_COLLIDABLE_HPP

#include <Arduino.h>

#include "Physics.hpp"

namespace Traffic
{
    class ICollidable
    {
    public:
        virtual ~ICollidable() = default;

        virtual auto OnCollidedWith(ICollidable* const t_collidable) -> void {}
        virtual auto GetPhysicsLayer() const -> Physics::Layer = 0;
    };
}

#endif
