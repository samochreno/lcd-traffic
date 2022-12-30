#ifndef TRAFFIC_CAMERA_HPP
#define TRAFFIC_CAMERA_HPP

#include <Arduino.h>

#include "Vec2.hpp"
#include "LCD.hpp"
#include "Maths.hpp"

namespace Traffic
{
    class Scene;

    class Camera
    {
    public:
        struct Resolution
        {
            Resolution() = delete;

            static constexpr size_t X = LCD::Resolution::X;
            static constexpr size_t Y = LCD::Resolution::Y;
        };

        Camera(Scene& t_scene);
        ~Camera() = default;

        static auto Start() -> void;

        auto FrameBegin() -> void;
        auto FrameEnd() -> void;

        auto GetPosition() -> Vec2<float> { return m_Position; }
        auto SetPosition(const Vec2<float>& t_position) -> void { m_Position = t_position; }

        auto GetAABB() const -> AABB<float>;

    private:
        Scene& m_Scene;
        Vec2<float> m_Position{};
    };
}

#endif
