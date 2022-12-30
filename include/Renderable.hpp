#ifndef TRAFFIC_RENDERABLE_HPP
#define TRAFFIC_RENDERABLE_HPP

#include <Arduino.h>

#include "Vec2.hpp"

namespace Traffic
{
    struct StringRef
    {
        constexpr StringRef(const char* const t_string, const size_t& t_length)
            : String{ t_string }, Length{ t_length }
        {
        }

        const char* String{};
        const size_t Length{};
    };

    class IRenderable
    {
    public:
        virtual ~IRenderable() = default;

        virtual auto GetVisualPosition() const -> Vec2<float> = 0;
        virtual auto GetVisualString() const -> StringRef = 0;
        virtual auto GetVisualDrawOrder() const -> uint8_t = 0;
    };
}

#endif
