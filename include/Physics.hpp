#ifndef TRAFFIC_PHYSICS_HPP
#define TRAFFIC_PHYSICS_HPP

#include <Arduino.h>

namespace Traffic
{
    class Physics
    {
    public:
        enum class Layer : uint8_t
        {
            None    = 0,
            Player  = 1 << 0,
            Enemy   = 1 << 1,
        };

        Physics() = delete;

        static auto Update() -> void;
    };
}

#endif
